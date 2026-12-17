#!/usr/bin/env python3
"""Compile C references into the buffers consumed by the kernel errata patcher.

Compiler output is checked and postprocessed before assembly. All intermediate
files are temporary; only the completed ShellCode.h is written to the tree.
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import NoReturn


ROOT = Path(__file__).resolve().parent
GCC = "aarch64-linux-gnu-gcc"
READELF = "aarch64-linux-gnu-readelf"
GCC_VERSION = "13.3.0"
IRM_PAYLOAD = ROOT / "IRM" / "Send.c"
IRM_PAYLOAD_LIMIT = 168


@dataclass(frozen=True)
class IrmVariant:
    """Registers used by one of the two IRM hook variants."""

    input_register: str
    temp_register: str


@dataclass(frozen=True)
class Patch:
    source: str
    macro: str
    irm: IrmVariant | None = None


SOURCES = (
    Patch("ACTLR_EL1/ShellCode.c", "ACTLR_EL1_UNIMPLEMENTED_PATCH"),
    Patch("AMCNTENSET0_EL0/ShellCode.c", "AMCNTENSET0_EL0_UNIMPLEMENTED_PATCH"),
    Patch(
        "IRM/PatchX10.c",
        "GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_PATCH",
        IrmVariant("x10", "x8"),
    ),
    Patch(
        "IRM/PatchX8.c",
        "GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_X8_VARIANT_PATCH",
        IrmVariant("x8", "x10"),
    ),
    Patch("PSCI_MEMPROTECT/ShellCode.c", "PSCI_MEMPROTECT_FAILING_PATCH"),
)


def fail(message: str) -> NoReturn:
    raise ValueError(message)


def validate_patches(patches: tuple[Patch, ...]) -> None:
    """Reject invalid or duplicate header macro names before generating."""
    names = set()
    for patch in patches:
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", patch.macro):
            fail(f"{patch.source}: invalid patch macro name {patch.macro!r}")
        if patch.macro in names:
            fail(f"{patch.source}: duplicate patch macro name {patch.macro!r}")
        names.add(patch.macro)


def is_instruction(line: str) -> bool:
    return line.startswith("\t") and not line.startswith("\t.")


def instructions(lines: list[str]) -> list[str]:
    return [line for line in lines if is_instruction(line)]


def is_metadata(line: str) -> bool:
    # GCC includes CFI, inline-assembly markers and source comments in its output.
    return (
        not line.strip()
        or line.startswith("\t.cfi_")
        or line.startswith("#")
        or line.startswith("//")
        or re.fullmatch(r"\.LF(?:B|E)\d+:", line) is not None
    )


def find_once(lines: list[str], line: str) -> int:
    matches = [index for index, value in enumerate(lines) if value == line]
    if len(matches) != 1:
        fail(f"expected exactly one {line!r}, found {len(matches)}")

    return matches[0]


def function_assembly(text: str, name: str) -> list[str]:
    """Extract a function while rejecting unexpected assembler directives."""
    lines = text.splitlines()
    start = find_once(lines, f"{name}:")
    end = next(
        (
            i
            for i in range(start + 1, len(lines))
            if lines[i].startswith(f"\t.size\t{name},")
        ),
        None,
    )
    if end is None:
        fail(f"{name}: missing function end")

    body = lines[start + 1 : end]
    for line in body:
        if not (
            is_metadata(line)
            or re.fullmatch(r"\.L\d+:", line)
            or is_instruction(line)
        ):
            fail(f"{name}: unexpected compiler output: {line!r}")

    return body


def assemble(assembly: str, temp: Path, require_boundaries: bool) -> bytes:
    """Assemble .text and verify it can be copied without linker assistance."""
    assembly_file = temp / "shellcode.S"
    object_file = temp / "shellcode.o"
    binary_file = temp / "shellcode.bin"

    assembly_file.write_text(assembly, encoding="utf-8", newline="\n")
    subprocess.run([GCC, "-c", str(assembly_file), "-o", str(object_file)], check=True)

    relocations = subprocess.check_output([READELF, "-r", str(object_file)], text=True)
    if "There are no relocations in this file." not in relocations:
        fail(f"generated shellcode contains relocations:\n{relocations}")

    sections = subprocess.check_output(
        ["aarch64-linux-gnu-objdump", "-h", str(object_file)], text=True
    ).splitlines()
    for index, line in enumerate(sections):
        fields = line.split()
        if len(fields) >= 3 and fields[0].isdigit():
            if (
                fields[1] != ".text"
                and int(fields[2], 16)
                and "ALLOC" in sections[index + 1]
            ):
                fail(f"nonempty allocated section outside .text: {fields[1]}")

    subprocess.run(
        [
            "aarch64-linux-gnu-objcopy",
            "-O", "binary",
            "-j", ".text",
            str(object_file),
            str(binary_file),
        ],
        check=True,
    )
    data = binary_file.read_bytes()
    if not data or len(data) % 4:
        fail("shellcode must be a nonempty sequence of aligned instructions")

    if require_boundaries:
        symbols = subprocess.check_output(
            ["aarch64-linux-gnu-objdump", "-t", str(object_file)], text=True
        ).splitlines()
        bounds = {}
        for line in symbols:
            fields = line.split()
            if (
                len(fields) == 5
                and fields[2] == ".text"
                and fields[4] in ("_Start", "_Payload")
            ):
                bounds[fields[4]] = int(fields[0], 16)
        if bounds != {"_Start": 0, "_Payload": len(data)}:
            fail("_Start must be at zero and _Payload at the end of .text")

    return data


def extract_patch_body(text: str) -> tuple[list[str], str]:
    """Remove the reference function's stack frame and continuation call."""
    function = function_assembly(text, "OslArm64TransferToKernel")
    prologue_end = find_once(function, "\tmov\tx29, sp")
    if instructions(function[: prologue_end + 1]) != [
        "\tstp\tx29, x30, [sp, -16]!",
        "\tmov\tx29, sp",
    ]:
        fail("unexpected function prologue")

    call = find_once(function, "\tbl\tDoSomething")
    if instructions(function[call:]) != [
        "\tbl\tDoSomething",
        "\tldp\tx29, x30, [sp], 16",
        "\tret",
    ]:
        fail("unexpected instructions after the continuation call")
    if call <= prologue_end or not re.fullmatch(r"\.L\d+:", function[call - 1]):
        fail("unexpected continuation label")

    continuation = function[call - 1][:-1]
    return function[prologue_end + 1 : call - 1], continuation


def redirect_module_scan(body: list[str], continuation: str, is_irm: bool) -> str:
    """Preserve the existing shellcode's first-module-only scan."""
    if len(body) < 4:
        fail("function body is too short")

    move = re.fullmatch(r"\tmov\t(x\d+), x0", body[0])
    load = re.fullmatch(r"\tldr\t(x\d+), \[(x\d+), 16\]!", body[1])
    if not move or not load or load.group(2) != move.group(1):
        fail("unexpected module-list entry sequence")

    head, entry = move.group(1), load.group(1)
    if body[2] != f"\tcmp\t{entry}, {head}":
        fail("unexpected module-list comparison")

    initial = re.fullmatch(r"\tbeq\t(\.L\d+)", body[3])
    if not initial:
        fail("unexpected empty-list branch")
    empty_label = initial.group(1)
    body[3] = "\tbeq\t_Payload"

    # IRM still needs the post-scan patching code; other variants continue directly.
    next_entry = find_once(body, f"\tldr\t{entry}, [{entry}]")
    if next_entry + 2 >= len(body) or body[next_entry + 1] != f"\tcmp\t{entry}, {head}":
        fail("unexpected next-module comparison")
    next_branch = re.fullmatch(r"\tbeq\t(\.L\d+)", body[next_entry + 2])
    if not next_branch:
        fail("unexpected next-module branch")
    scan_done = next_branch.group(1)
    body[next_entry + 2] = f"\tb\t{scan_done if is_irm else '_Payload'}"

    if is_irm:
        # Empty lists now branch straight to the continuation, bypassing initialization.
        empty = find_once(body, f"{empty_label}:")
        if (
            empty + 3 >= len(body)
            or body[empty : empty + 3] != [
                f"{empty_label}:", "\tmov\tx3, 0", "\tmov\tx4, 0",
            ]
            or body[empty + 3] != f"{scan_done}:"
        ):
            fail("unexpected empty-list initialization")
        if any(empty_label in line for line in body[:empty] + body[empty + 1 :]):
            fail("empty-list label has additional references")
        del body[empty : empty + 3]
        exit_branch = find_once(body, f"\tbeq\t{continuation}")
        body[exit_branch] = "\tbeq\t_Payload"
        return ""

    if empty_label != continuation or scan_done != continuation:
        fail("unexpected continuation targets")

    return "_Dead:\n\tb\t_Dead\n"


def validate_patch_body(body: list[str]) -> None:
    """Check that the injected patch preserves the hook's registers and stack."""
    for line in body:
        if re.fullmatch(r"\.L\d+:", line):
            continue
        if not line.startswith("\t") or line.startswith("\t.") or ";" in line:
            fail(f"unexpected assembly directive or label: {line!r}")
        if re.search(r"\b(?:[xw](?:1[89]|2\d|30)|sp|[vqdshb]\d+)\b", line):
            fail(f"shellcode uses a preserved register or stack: {line.strip()}")
        if line != body[0] and re.search(r"\b[wx][01]\b", line):
            fail(f"shellcode uses an original argument register: {line.strip()}")
        if re.match(r"\t(?:bl|blr|br|ret)\b", line):
            fail(f"shellcode contains a call or return: {line.strip()}")


def postprocess_patch(text: str, is_irm: bool) -> str:
    body, continuation = extract_patch_body(text)
    footer = redirect_module_scan(body, continuation, is_irm)
    validate_patch_body(body)

    # The next buffer, or the original transfer function, begins at _Payload.
    body_text = "\n".join(body)
    return (
        "/* Generated from the C reference by generate-shellcode.py. */\n"
        f"_Start:\n{body_text}\n"
        f"{footer}.text\n.align 4\n_Payload:\n"
    )


def postprocess_irm_payload(text: str, input_register: str, source: Path) -> str:
    """Replace GCC's saved-register frame with the original payload wrapper."""
    body = [
        line
        for line in function_assembly(text, "IrmPayload")
        if not is_metadata(line)
    ]
    if body[:2] != [
        "\tstp\tx20, x21, [sp, -32]!",
        "\tstr\tx22, [sp, 16]",
    ]:
        fail(f"{source}: unexpected payload prologue")
    if len(body) < 10:
        fail(f"{source}: payload function is too short")

    # GCC's no-IRM path follows the epilogue and branches back to its return.
    tail = body[-7:]
    if not re.fullmatch(r"\.L\d+:", tail[0]) or not re.fullmatch(r"\.L\d+:", tail[4]):
        fail(f"{source}: unexpected payload exit labels")
    exit_label, no_irm = tail[0][:-1], tail[4][:-1]
    if tail[1:] != [
        "\tldr\tx22, [sp, 16]",
        "\tldp\tx20, x21, [sp], 32",
        "\tret",
        f"{no_irm}:",
        f"\tmsr icc_sgi1r_el1, {input_register}",
        f"\tb\t{exit_label}",
    ]:
        fail(f"{source}: unexpected payload epilogue")
    core = body[2:-7]
    if not core or not re.fullmatch(
        rf"\ttbz\t{input_register}, \d+, {re.escape(no_irm)}", core[0]
    ):
        fail(f"{source}: unexpected IRM branch")
    if any(exit_label in line for line in core):
        fail(f"{source}: unexpected branch to payload epilogue")

    for line in core:
        if re.fullmatch(r"\.L\d+:", line):
            continue
        if ";" in line:
            fail(f"{source}: multiple instructions on one line are not allowed")
        if re.search(r"\b(?:sp|[vqdshb]\d+)\b", line):
            fail(f"{source}: payload uses the stack or vector registers: {line.strip()}")
        registers = re.findall(r"\b[wx](\d+)\b", line)
        if any(int(register) not in (8, 9, 10, 20, 21, 22) for register in registers):
            fail(f"{source}: payload uses an unexpected register: {line.strip()}")
        if re.match(r"\t(?:bl|blr|br|ret)\b", line):
            fail(f"{source}: payload contains a call or return: {line.strip()}")

    # Preserve the existing payload's x20-x22 clobbers and x29/x30 wrapper.
    core_text = "\n".join(core)
    return (
        "/* Generated from Send.c by generate-shellcode.py. */\n"
        ".text\n.align 2\n.global PreOslArm64TransferToKernel\n"
        "PreOslArm64TransferToKernel:\n"
        "\tstp\tx29, x30, [sp, -16]!\n\tmov\tx29, sp\n"
        f"{core_text}\n"
        f"\tb\t{exit_label}\n{no_irm}:\n{tail[5]}\n{exit_label}:\n"
        "\tldp\tx29, x30, [sp], 16\n\tret\n"
    )


def prepare_irm_source(source: Path) -> str:
    """Adapt the readable reference to the register ABI of the existing hook."""
    text = source.read_text(encoding="utf-8")

    def replace_once(old: str, new: str) -> None:
        nonlocal text
        if text.count(old) != 1:
            fail(f"{source}: expected exactly one {old!r}")
        text = text.replace(old, new, 1)

    send = re.compile(
        r"ArmGicV3SendNsG1Sgi\(\(\(SGI & "
        r"(0x[0-9a-fA-F]+[uUlL]*)\) \| (\d+)\) \| "
        r"\((v2\s*<<\s*\d+)\)\);"
    )
    match = send.search(text)
    if match is None or len(send.findall(text)) != 1:
        fail(f"{source}: unsupported IRM send expression")
    loop_start = text.find("    do {")
    loop_end = text.find("    } while (", loop_start)
    if loop_start < 0 or loop_end < 0 or not loop_start < match.start() < loop_end:
        fail(f"{source}: expected an IRM send loop")
    loop = text[loop_start:loop_end].replace(match.group(0), "", 1)
    if re.search(r"\bSGI\b", loop):
        fail(f"{source}: the IRM send loop cannot otherwise access SGI")
    mask = int(match.group(1).rstrip("uUlL"), 16)
    value = int(match.group(2))
    if mask > 0xFFFFFFFFFFFFFFFF or value > 0xFFFFFFFFFFFFFFFF:
        fail(f"{source}: IRM send constant does not fit in UINT64")
    base_mask = mask | value
    affinity = match.group(3)

    replace_once(
        "void Send(UINT64 SGI, UINT64 CurrentMpidr)\n{",
        "void IrmPayload(void)\n{\n"
        "  register UINT64 SGI IRM_REGISTER(IRM_INPUT_REGISTER);\n"
        '  asm volatile("" : "=r"(SGI));',
    )
    replace_once(
        "    UINT64 v1 = CurrentMpidr",
        f"    IRM_PREPARE_BASE(0x{base_mask:016X}ULL, {value}ULL);\n"
        '    register UINT64 v1 IRM_REGISTER("x9") = IRM_CURRENT_MPIDR()',
    )
    replace_once(
        "    UINT64 v2 =",
        '    IRM_KEEP(v1);\n    register UINT64 v2 IRM_REGISTER("x20") =',
    )
    replace_once("    UINT32 v3 =", '    register UINT32 v3 IRM_REGISTER("w21") =')
    replace_once(
        "    do {",
        "    IRM_KEEP(v2);\n    IRM_KEEP(v3);\n"
        "    do {\n      IRM_KEEP(v1);",
    )
    replace_once(match.group(0), f"IRM_SEND_AFFINITY({affinity});")
    replace_once(
        "    } while (",
        "      IRM_KEEP(v2);\n      IRM_KEEP(v3);\n    } while (",
    )
    replace_once("ArmGicV3SendNsG1Sgi(SGI);", "IRM_SEND(SGI);")
    return '#include "PayloadSupport.h"\n' + text


def generate_irm_payload(variant: IrmVariant, temp: Path) -> bytes:
    """Compile the shared IRM C source for one hook register."""
    source = IRM_PAYLOAD
    prepared = temp / "Send.c"
    prepared.write_text(prepare_irm_source(source), encoding="utf-8")
    raw = temp / "irm.s"

    subprocess.run(
        [
            GCC,
            "-S",
            "-Os",
            "-fno-stack-protector",
            "-fno-shrink-wrap",
            "-falign-loops=1",
            "-falign-jumps=1",
            "-DIRM_PAYLOAD_BUILD",
            f'-DIRM_INPUT_REGISTER="{variant.input_register}"',
            f'-DIRM_TEMP_REGISTER="{variant.temp_register}"',
            "-I", str(source.parent),
            str(prepared),
            "-o", str(raw),
        ],
        check=True,
    )

    result = postprocess_irm_payload(
        raw.read_text(encoding="utf-8"), variant.input_register, source
    )
    payload = assemble(result, temp, False)
    if len(payload) > IRM_PAYLOAD_LIMIT:
        fail(f"{source}: payload exceeds the {IRM_PAYLOAD_LIMIT}-byte reserved region")

    return payload


def insert_irm_payload(content: str, payload: bytes, source: Path) -> str:
    """Insert little-endian payload writes into a temporary patch reference."""
    marker = "        /* IRM_PAYLOAD */"
    if content.count(marker) != 1:
        fail(f"{source}: expected exactly one IRM_PAYLOAD marker")

    assignments = []
    for offset in range(0, len(payload), 8):
        chunk = payload[offset : offset + 8]
        bits = len(chunk) * 8
        value = int.from_bytes(chunk, "little")
        address = "CodeLocation"
        if offset:
            address += f" + ARM64_TOTAL_INSTRUCTION_LENGTH({offset // 4})"
        assignments.append(
            f"        *(UINT{bits} *)({address}) = 0x{value:0{bits // 4}X}ULL;\n"
        )

    return content.replace(marker, "".join(assignments).rstrip("\n"))


def generate_patch(source: Path, content: str, is_irm: bool, temp: Path) -> bytes:
    """Compile and validate a patch, then return its standalone instructions."""
    if not is_irm and content.count("\n    SHELLCODE_FIRST_MODULE_ONLY;\n  }\n") != 1:
        fail(
            f"{source}: expected one SHELLCODE_FIRST_MODULE_ONLY marker "
            "at the end of the module loop"
        )

    raw = temp / "raw.s"
    staged_source = temp / source.name
    staged_source.write_text(content, encoding="utf-8", newline="\n")

    command = [
        GCC,
        "-S",
        "-O1",
        "-fno-stack-protector",
        "-DSHELLCODE_ASSEMBLY_GENERATION",
        "-I", str(source.parent),
    ]
    if is_irm:
        command.append("-fno-thread-jumps")

    subprocess.run(command + [str(staged_source), "-o", str(raw)], check=True)
    result = postprocess_patch(raw.read_text(encoding="utf-8"), is_irm)
    return assemble(result, temp, True)


def format_header(buffers: list[tuple[str, bytes]]) -> str:
    parts = []
    for macro, data in buffers:
        lines = [
            "    " + ", ".join(f"0x{byte:02X}" for byte in data[offset : offset + 12])
            for offset in range(0, len(data), 12)
        ]
        parts.append(f"#define {macro} \\\n" + ", \\\n".join(lines))

    return "\n\n".join(parts)


def write_header(header: Path, content: str) -> None:
    """Replace the header only after all buffers were generated successfully."""
    with tempfile.NamedTemporaryFile(
        mode="w", encoding="utf-8", newline="\n", dir=header.parent, delete=False
    ) as output:
        replacement = Path(output.name)
        try:
            output.write(content)
            output.flush()
            os.chmod(replacement, header.stat().st_mode if header.exists() else 0o644)
            os.replace(replacement, header)
        finally:
            replacement.unlink(missing_ok=True)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--write", action="store_true", help="write the generated header (default)"
    )
    parser.parse_args()

    validate_patches(SOURCES)

    version = subprocess.check_output([GCC, "-dumpfullversion"], text=True).strip()
    if version != GCC_VERSION:
        fail(f"expected {GCC} {GCC_VERSION}, found {version}")
    os.environ["LC_ALL"] = "C"

    with tempfile.TemporaryDirectory() as directory:
        temp = Path(directory)
        buffers = []
        for patch in SOURCES:
            reference = ROOT / patch.source
            content = reference.read_text(encoding="utf-8")

            if patch.irm is not None:
                payload = generate_irm_payload(patch.irm, temp)
                content = insert_irm_payload(content, payload, reference)

            data = generate_patch(reference, content, patch.irm is not None, temp)
            buffers.append((patch.macro, data))

        header = ROOT.parent / "ShellCode.h"
        write_header(header, format_header(buffers))
        print(f"Updated {header}.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, subprocess.CalledProcessError, ValueError) as error:
        print(f"generate-shellcode: {error}", file=sys.stderr)
        sys.exit(1)
