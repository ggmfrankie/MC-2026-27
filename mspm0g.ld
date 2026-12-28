/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 128K
    /* ECC unchecked region */
    SRAM (rwx) : ORIGIN = 0x20200000, LENGTH = 32K
    BCR_CONFIG (r): ORIGIN = 0x41c00000, LENGTH = 0x80
    BSL_CONFIG (r): ORIGIN = 0x41c00100, LENGTH = 0x80
}

SECTIONS
{
    .text (READONLY):
    {
        __vtors_start = .;
        KEEP(*(.vectors))
        . = ALIGN(4);
        *(.text .text*)
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
        *(.rodata*)
        . = ALIGN(4);
    } >FLASH

    .data : 
    {
        __data_start = .;
        *(.data .data*) 
        . = ALIGN(4);
        __data_end = .;  
    } >SRAM AT> FLASH

    __load_data_start = LOADADDR(.data);
    __data_size = SIZEOF(.data);

    .bss (NOLOAD):
    {
        __bss_start = .;
        /* __bss_start__ and __bss_end__ are required by
         * newlib's _mainCRTStartup and thus exported to
         * allow linking without --gc-sections.
         */
        __bss_start__ = .;
        *(.bss .bss*)
        . = ALIGN(4);
        __bss_end = .;
        __bss_end__ = .;
    } >SRAM

    /* end is required by newlib in order to know
     * where the heap begins
     */
    PROVIDE(end = .);

    __stack_start = ORIGIN(SRAM) + LENGTH(SRAM);
}
