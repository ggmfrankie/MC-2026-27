/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#include <stdint.h>

extern int  main( void );
extern void __libc_init_array();

/* Linker symbols */
extern uint32_t __data_start;
extern uint32_t __data_end;
extern uint32_t __load_data_start;
extern uint32_t __bss_start;
extern uint32_t __bss_end;
extern uint32_t __stack_start;

/* Copies .data to loadaddr in RAM, zeros .bss and calls main */
void _reset_start()
{
        for (int i = 0; (&__data_start + i) < &__data_end; i += 1) {
                *((uint32_t *)(&__data_start + i)) = *((uint32_t *)(&__load_data_start + i));
        }

        for (int i = 0; (&__bss_start + i) < &__bss_end; i += 1) {
                *((uint32_t *)(&__bss_start + i)) = 0;
        }

        __libc_init_array();
        main();

        while (1) {
                __asm ("nop");
        }
}

/* Fault handlers */
void irq_handler_default();
void irq_handler_nmi() __attribute__((weak));
void irq_handler_hardfault() __attribute__((weak));

/* Other core exceptions */
extern void irq_handler_svc() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_pendsv() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_systick() __attribute__((weak, alias("irq_handler_default")));

/* Peripheral interrupts */
extern void irq_handler_group0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_group1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_timg8() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_uart3() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_adc0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_adc1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_canfd0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_dac0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_spi0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_spi1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_uart1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_uart2() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_uart0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_timg0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_timg6() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_tima0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_tima1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_timg7() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_timg12() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_i2c0() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_i2c1() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_aes() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_rtc() __attribute__((weak, alias("irq_handler_default")));
extern void irq_handler_dma() __attribute__((weak, alias("irq_handler_default")));

void irq_handler_nmi()
{
        while (1) {
                __asm ("nop");
        }
}

void irq_handler_hardfault()
{
        while (1) {
                __asm ("nop");
        }
}

void irq_handler_default()
{
        while (1) {
                __asm ("nop");
        }
}


#define NO_ISR 0
void * const vector_table[] __attribute__((section(".vectors"))) = {
        [0] = &__stack_start,
        [1] = _reset_start,
        [2] = irq_handler_nmi,
        [3] = irq_handler_hardfault,
        [15] = irq_handler_systick,
        [17] = irq_handler_group1
};
