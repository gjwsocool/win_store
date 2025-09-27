ENTRY(main)
SECTIONS
{
    .  = 0x48000000;

    .text :
    {
        main.o(.text)
        *(.text)
    }

    .data : 
    {
        *(.data)
    }

    .bss : 
    {
        *(.bss)
    }
}
