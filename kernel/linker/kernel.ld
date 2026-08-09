/* kernel.ld - Linker script for the kernel */

ENTRY(start)

SECTIONS
{
    . = 1M;

    .boot :
    {
        *(.multiboot)
        *(.boot)
    }

    .text :
    {
        *(.text)
    }

    .rodata :
    {
        *(.rodata)
    }

    .data :
    {
        *(.data)
    }

    .bss :
    {
        COMMON*(.bss)
        *(.bss)
        *(COMMON)
    }
}
