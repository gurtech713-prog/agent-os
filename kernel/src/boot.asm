; boot.asm - Simple bootloader entry point
; This is a minimal 32-bit bootloader stub

[bits 32]
[global start]
[extern kernel_main]

section .multiboot
align 4
    dd 0x1BADB002      ; magic number
    dd 0x0             ; flags
    dd 0x100000000 - (0x1BADB002 + 0x0) ; checksum

section .text
start:
    mov edi, eax  ; pass Multiboot magic number
    mov esi, ebx  ; pass pointer to Multiboot structure
    call kernel_main
    cli
.hang:
    hlt
    jmp .hang

section .note.GNU-stack noalloc noexec nowrite progbits
