#include <stdint.h>

/* 上一步 linker.ld 导出的 6 个符号,名字必须一字不差 */
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

void main(void);

/* ---- 复位:芯片上电后跑的第一段代码 ---- */
void Reset_Handler(void)
{
    /* 把 .data 的初值从 FLASH 镜像拷进 SRAM */
    uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata; ) *dst++ = *src++;

    /* 把 .bss 清零 */
    for (uint32_t *dst = &_sbss; dst < &_ebss; ) *dst++ = 0;

    main();
    while (1) { }        /* main 不应该返回 */
}

void Default_Handler(void) { while (1) { } }

/* ---- 向量表:落在地址 0x0 ---- */
typedef void (*vector_t)(void);

const vector_t vector_table[] __attribute__((section(".isr_vector"))) = {
    (vector_t)(&_estack),   /* [0]  初始栈指针 SP                    */
    Reset_Handler,          /* [1]  复位                             */
    Default_Handler,        /* [2]  NMI                              */
    Default_Handler,        /* [3]  HardFault                        */
    Default_Handler,        /* [4]  MemManage                        */
    Default_Handler,        /* [5]  BusFault                         */
    Default_Handler,        /* [6]  UsageFault                       */
    0, 0, 0, 0,             /* [7..10] 保留                          */
    Default_Handler,        /* [11] SVCall                           */
    Default_Handler,        /* [12] Debug Monitor                    */
    0,                      /* [13] 保留                             */
    Default_Handler,        /* [14] PendSV   ← 以后上下文切换住这里   */
    Default_Handler,        /* [15] SysTick  ← 下一步的时钟中断住这里 */
};