#include "mspm0/core.h"
#include "mspm0/mspm0g.h"

#include <stdint.h>
#include <stdio.h>


int main()
{
        /* Enable GPIO ports */
        GPIOA->PWREN = 0x26000001;
        GPIOB->PWREN = 0x26000001;

        return 0;
}

void irq_handler_systick()
{

}
void irq_handler_group1()
{

}
