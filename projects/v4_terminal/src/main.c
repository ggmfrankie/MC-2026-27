#include "mspm0/core.h"
#include "mspm0/mspm0g.h"

#include <stdint.h>
#include <stdio.h>

#include "Terminal.h"
#include "Uart.h"
#include "Utils.h"

constexpr Connection LED_R = newConnection(PINCM_PB4, 4);
constexpr Connection LED_G = newConnection(PINCM_PB20, 20);
constexpr Connection LED_B = newConnection(PINCM_PB13, 13);

int main() {
        /* Enable GPIO ports */
        enableGPIO();
        enableSystick(100);

        enableAsOutput(&LED_R);
        enableAsOutput(&LED_G);
        enableAsOutput(&LED_B);

        Uart_init();

        Terminal_run();

        return 0;
}

void irq_handler_systick() {}

void irq_handler_group1() {}
