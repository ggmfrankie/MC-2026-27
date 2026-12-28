#include "mspm0/core.h"
#include "mspm0/mspm0g.h"

#include <stdint.h>
#include <stdio.h>
#include "Utils.h"


int main()
{
        /* Enable GPIO ports */
        enableGPIO();
        enableSystick(100);

        return 0;
}

void irq_handler_systick()
{

}
void irq_handler_group1()
{

}
