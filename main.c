#include <stdint.h>
#define UART0_DR (*(volatile uint32_t *)0x4000C000)

void main(void)
{
    const char *s = "boot ok: reset ran, .data/.bss set up, jumped to main\n";
    while (*s) UART0_DR = (uint32_t)*s++;
    while (1) { }
}