OUTPUT_ARCH(m68hc11)
ENTRY(reset)

MEMORY
{
    STATE   (rw) : ORIGIN = 0x0000, LENGTH = 0x0300
    STACK   (rw) : ORIGIN = 0x0300, LENGTH = 0x0100
    PROGRAM (rx) : ORIGIN = 0x7100, LENGTH = 0x8ed6
    VECTORS (r)  : ORIGIN = 0xffd6, LENGTH = 0x002a
}

__stack_top = ORIGIN(STACK) + LENGTH(STACK) - 1;

SECTIONS
{
    .text : { *(.text .text.*) *(.rodata .rodata.*) } > PROGRAM
    .vectors : { KEEP(*(.vectors)) } > VECTORS
    .bss (NOLOAD) :
    {
        __bss_start = .;
        *(.bss .bss.*)
        __bss_end = .;
    } > STATE
    .data : { *(.data .data.*) } > STATE
}

ASSERT(SIZEOF(.vectors) == LENGTH(VECTORS), "Incorrect HC11 vector table size")
ASSERT(SIZEOF(.bss) > 0, "Reset expects nonempty working state")
ASSERT(SIZEOF(.data) == 0, "Startup does not copy initialized data")
