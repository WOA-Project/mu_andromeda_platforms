#!/usr/bin/env bash
set -euo pipefail

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
case ${1:---write} in
  --write|--from-c) ;;
  *) echo "Usage: $0 [--write]" >&2; exit 2 ;;
esac
if (( $# > 1 )); then
  echo "Usage: $0 [--write]" >&2
  exit 2
fi

python3 "$script_dir/generate-shellcode.py" --write
