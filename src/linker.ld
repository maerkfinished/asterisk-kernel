ENTRY(_start)

SECTIONS
{
    . = 0x8400;

    .text : ALIGN(4)
    {
        *(.text.entry)
        *(.text*)
    }

    .rodata : ALIGN(4)
    {
        *(.rodata*)
    }

    .data : ALIGN(4)
    {
        *(.data*)
    }

    .bss : ALIGN(4)
    {
        _bss_start = .;
        *(COMMON)
        *(.bss*)
        _bss_end = .;
    }
}
