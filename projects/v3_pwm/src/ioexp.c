#include "mspm0/mspm0g.h"
#include "i2c.h"

#define IOEXP_ADDR 0x20

static void i2c_init()
{
        /* PB2: I2C1 SCL, PB3: I2C1 SDA */
        IOMUX->PINCM[PINCM_PB2] = (1 << 18) | (1 << 17) | (1 << 7) | 4;
        IOMUX->PINCM[PINCM_PB3] = (1 << 25) | (1 << 18) | (1 << 17) | (1 << 7) | 4;

        i2c_config(1, I2C_FREQ_100KHZ);
}

void ioexp_init()
{
        i2c_init();

        /* Write IODIR (0x00) to 0x00 to make all
         * GPIOs outputs.
         */

         char i2cdata[] = {0x00, 0x00};
         i2c_write(1, IOEXP_ADDR, i2cdata, 2, 1);
}

void ioexp_write(uint8_t data)
{
        /* Write GPIO (0x09) with data to set
         * GPIO outputs accordingly.
         */
        char i2cdata[2];
        i2cdata[0] = 0x09;
        i2cdata[1] = data;

        i2c_write(1, IOEXP_ADDR, i2cdata, 2, 1);
}
