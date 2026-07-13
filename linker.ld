/* lm3s6965evb: Flash @ 0x0 (256K), SRAM @ 0x20000000 (64K) */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

/* 栈顶 = SRAM 末尾(栈向下增长) */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    /* 向量表必须落在地址 0x0 */
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text : { *(.text*) *(.rodata*) } > FLASH

    /* .data 运行时在 SRAM,但初值镜像存在 FLASH 里 */
    _sidata = LOADADDR(.data);
    .data : {
        _sdata = .;
        *(.data*)
        _edata = .;
    } > SRAM AT> FLASH

    .bss : {
        _sbss = .;
        *(.bss*) *(COMMON)
        _ebss = .;
    } > SRAM
}
