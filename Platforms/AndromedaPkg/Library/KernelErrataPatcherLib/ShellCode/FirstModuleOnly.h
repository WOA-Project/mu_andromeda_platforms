/* The assembly postprocessor turns the generated next-module branch into an
   unconditional continuation, preserving the existing shellcode behavior. */
#if defined(SHELLCODE_ASSEMBLY_GENERATION)
#define SHELLCODE_FIRST_MODULE_ONLY ((void)0)
#else
#define SHELLCODE_FIRST_MODULE_ONLY break
#endif
