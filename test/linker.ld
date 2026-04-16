ENTRY(handle_reset)

FLASH_START = 0x0;
FLASH_SIZE = 2M;
IVT_SIZE = 172 * 4;

/* MCX N Reference Manual (MCXNP184M150F70RM): Table 16. System memory map */
MEMORY
{
    flash_ivt (r) : org = FLASH_START, l = IVT_SIZE
    flash_data (rx) : org = FLASH_START + IVT_SIZE, l = FLASH_SIZE - IVT_SIZE
    sram (rw) : org = 0x20000000, l = (0x2004FFFF - 0x20000000) + 1 /* excluding RAMG and RAMH because (depending on config) they are used for ECC? I don't wanna touch that rn */
}

SECTIONS
{
    .ivt : ALIGN(4) {
		KEEP(*(.ivt))
	}>flash_ivt

    .text : ALIGN(4) {
		*(.text)
        *(.text*)
	}>flash_data

    .rodata : ALIGN(4) {
        *(.rodata)
        *(.rodata*)
    }>flash_data

    .data : ALIGN(4) {
        __data_start = .;
        *(.data)
        *(.data*)
        __data_end = .;
    }>sram AT >flash_data
    __data_load = LOADADDR(.data);

    .bss : ALIGN(4) {
        __bss_start = .;
        *(.bss)
        *(.bss*)
        __bss_end = .;
    }>sram

    /DISCARD/ : { *(.comment) *(.gnu*) *(.note*) *(.eh_frame*) }
}
