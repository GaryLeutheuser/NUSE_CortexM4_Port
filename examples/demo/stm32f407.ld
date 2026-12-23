MEMORY
{
    flash (rx) : ORIGIN = 0x08000000, LENGTH = 1024K
    ram (rwx)  : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    VECTORTABLE   : { KEEP(*(.vector_table)) } > flash

    /*
      .glue_7t, .glue_7, .vfp11_veneer, and .v4_bx would otherwise be orphaned; 
      all copied from default linker script
    */
    TEXT :
    {
        *(.text*) *(.rodata*) *(.glue_7t) *(.glue_7) *(.vfp11_veneer) *(.v4_bx);
        . = ALIGN(4);
    } > flash

    DATA          : { _sdata = . ; *(.data*); _edata = .; } > ram AT> flash
    _data_flash = LOADADDR(DATA);

    BSS           : { _sbss = .; *(.bss*); _ebss = .; } > ram

    _stack_pointer = ORIGIN(ram) + LENGTH(ram);

    /*
      these would otherwise be orphaned; copied verbatim placements from default linker script
    */
    .iplt     : { *(.iplt) }
    .rel.dyn  : { *(.rel.iplt) }
    .igot.plt : { *( .igot.plt) }
    .comment 0 (INFO) : { *(.comment); LINKER_VERSION; }
    .debug          0 : { *(.debug) }
    .debug_info     0 : { *(.debug_info) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_line     0 : { *(.debug_line) }
    .debug_str      0 : { *(.debug_str) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_rnglists 0 : { *(.debug_rnglists) }
    .debug_loclists 0 : { *(.debug_loclists) }
    .debug_line_str 0 : { *(.debug_line_str) }
    .ARM.attributes 0 : { KEEP (*(.ARM.attributes)) }
}

ENTRY(Reset_Handler);