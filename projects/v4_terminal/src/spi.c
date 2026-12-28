/* 
* This file is licensed under the GNU General Public License version 3.
* See the LICENSE file for details.
*
* Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
*/

#include "mspm0/mspm0g.h"
#include "spi.h"

#include <sys/types.h>

static volatile struct spi_regs *getregs(int spi)
{
        if (spi == 0) {
                return SPI0;
        } else if (spi == 1) {
                return SPI1;
        } else {
                return NULL;
        }
}

void spi_init()
{
        /* Initialize SPI peripheral */
}

/* Note: This API is used by the SH1106 driver.
 */
int spi_xfer(int spi, uint16_t txdata, uint16_t *rxbuf)
{
        /* Get register pointer for SPI peripheral.
           (spi == 0: dev = SPI0, spi == 1: dev = SPI1)
           SPI registers can then be accessed by dev->REGISTER.
         */
        volatile struct spi_regs *dev = getregs(spi);

        
        return 0;
}


