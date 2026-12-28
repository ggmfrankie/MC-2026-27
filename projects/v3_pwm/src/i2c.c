/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#include "mspm0/mspm0g.h"
#include <sys/types.h>

static uint32_t clk_getfreq()
{
        return 32000000UL;
}

static volatile struct i2c_regs *getregs(int i2c)
{
        if (i2c == 0) {
                return I2C0;
        } else if (i2c == 1) {
                return I2C1;
        } else {
                return NULL;
        }
}

int i2c_config(int i2c, int i2c_freq)
{
        volatile struct i2c_regs *dev = getregs(i2c);

        if (dev == NULL)
                return -1;

        /* Reset */
        dev->RSTCTL = 0xb1000001;

        /* Power up peripheral */
        dev->PWREN = 0x26000001;

        /* Select SYSCLK without prescaler */
        dev->CLKSEL &= ~((1 << 3) | (1 << 2) | (1 << 1));
        dev->CLKSEL |= (1 << 3);
        dev->CLKDIV &= ~((1 << 2) | (1 << 1) | 1);

        /* Configure TPR to set I2C frequency
         * TPR = (I2C_CLK / ((I2C_FREQ * 10) - 1 
         */
        dev->MASTER.MTPR = (clk_getfreq() / (i2c_freq * 10)) - 1;
        
        /* Enable */
        dev->MASTER.MCR |= 1;

        return 0;
}

/* I2C control flags (MCTR) */
#define MCTR_RUN (1 << 0)
#define MCTR_START (1 << 1)
#define MCTR_STOP (1 << 2)
#define MCTR_ACK (1 << 3) 

/* I2C status flags (MSR) */
#define MSR_BUSY (1 << 0)
#define MSR_ERROR (1 << 1)
#define MSR_ADRACK (1 << 2)
#define MSR_DATACK (1 << 3)
#define MSR_IDLE (1 << 5)
#define MSR_BUSBSY (1 << 6)

/* I2C RIS Bits */
#define CRXDONE (1 << 0)
#define CTXDONE (1 << 1)
#define CRXFIFOTRIG (1 << 2)
#define CTXFIFOTRIG (1 << 3)
#define CRXFULL (1 << 4)
#define CTXEMPTY (1 << 5)

int i2c_write(int i2c, uint8_t i2caddr, const uint8_t *data, size_t len, int stop)
{
        int rv = 0;

        volatile struct i2c_regs *dev = getregs(i2c);
        if (dev == NULL)
                return -1;
        
        /* Program new burst write */
        dev->MASTER.MCTR = 0;
	dev->MASTER.MSA = i2caddr << 1;
        dev->MASTER.MCTR = (dev->MASTER.MCTR & ~(0xfff << 16)) | (len << 16);

        if (stop) {
                dev->MASTER.MCTR |= MCTR_START | MCTR_RUN | MCTR_STOP;
        } else {
		dev->MASTER.MCTR |= MCTR_START | MCTR_RUN;
	}

	for (int i = 0; i < len; i++) {
		dev->MASTER.MTXDATA = data[i];
	}

        while ((dev->CPU_INT.RIS & CTXDONE) == 0) {
                ;
        }
        dev->CPU_INT.ICLR = CTXDONE;

        while ((dev->MASTER.MSR & MSR_BUSY) != 0) {
                ;
        }
        
        /* Without this, consecutive calls will break things badly */
        if (stop) {
                while ((dev->MASTER.MSR & MSR_IDLE) == 0) {
                        ;
                }
        }

        return rv;
}

int i2c_read(int i2c, uint8_t i2caddr, uint8_t *buf, size_t len, int stop)
{
        int rv = 0;

        volatile struct i2c_regs *dev = getregs(i2c);
        if (dev == NULL) {
                return -1; 
        }
        
        /* Program new burst read */
        dev->MASTER.MCTR = 0;
	dev->MASTER.MSA = (i2caddr << 1) | 1;
        dev->MASTER.MCTR = (dev->MASTER.MCTR & ~(0xfff << 16)) | (len << 16);

        if (stop) {
                dev->MASTER.MCTR |= MCTR_START | MCTR_RUN | MCTR_STOP;
        } else {
		dev->MASTER.MCTR |= MCTR_START | MCTR_RUN;
	}

	for (int i = 0; i < len; i++) {
                while ((dev->CPU_INT.RIS & CRXFIFOTRIG) == 0) {
                        __asm("nop");
                }

                /* FIXME: This only works with a (default) trigger
                   level of 1. */
                buf[i] = dev->MASTER.MRXDATA;                
                dev->CPU_INT.ICLR = CRXFIFOTRIG;
	}

        while ((dev->CPU_INT.RIS & CRXDONE) == 0) {
                ;
        }
        dev->CPU_INT.ICLR = CRXDONE;

        while ((dev->MASTER.MSR & MSR_BUSY) > 0) {
                ;
        }

        /* Without this, consecutive calls will break things badly */
        if (stop) {
                while ((dev->MASTER.MSR & MSR_IDLE) == 0) {
                        ;
                }
        }

        return rv;
}

/* Compat */
int i2c_send(int i2c, uint8_t i2caddr, const uint8_t *data, size_t len)
{
        i2c_write(i2c, i2caddr, data, len, 1);
}
