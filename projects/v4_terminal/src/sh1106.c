/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#include "sh1106.h"
#include "spi.h"
#include "i2c.h"

#include "mspm0/mspm0g.h"

#include <sys/types.h>
#include <memory.h>

#define CMD_DISPLAY_OFF		0xAE
#define CMD_DISPLAY_ON		0xAF
#define CMD_SET_CONTRAST	0x81
#define CMD_DISP_NORMAL		0xA6
#define CMD_DISP_INVERT		0xA7
#define CMD_SHOW_ALL_ON		0xA5
#define CMD_SHOW_GDDRAM		0xA4
#define CMD_SET_STARTLINE	0x40
#define CMD_NO_REMAP_SEG0	0xA0
#define CMD_REMAP_SEG0		0xA1
#define CMD_SET_MUX		0xA8
#define CMD_SET_SCAN_NORM	0xC0
#define CMD_SET_SCAN_INV	0xC8
#define CMD_SET_VOFFSET		0xD3
#define CMD_SET_COM_PINS	0xDA
#define CMD_SET_CLKDIV_OSC	0xD5
#define CMD_SET_PRECHARGE	0xD9
#define CMD_SET_ADDR_MODE	0x20
#define CMD_SET_COL_STARTEND	0x21
#define CMD_SET_PAGE_STARTEND	0x22
#define CMD_SET_CHPUMP		0x8D
#define SH1106_CMD_SETCOL_L     0x00
#define SH1106_CMD_SETCOL_H     0x10
#define SH1106_CMD_SETPAGE      0xb0

static const uint8_t init_commands[] = {
	CMD_DISPLAY_OFF,
	CMD_SET_MUX, 63,
	CMD_SET_CHPUMP, 0x14,
	CMD_SET_PRECHARGE, 0xf1,
	//CMD_SET_CONTRAST, 0x7f,
	CMD_DISP_NORMAL,
	//CMD_SHOW_ALL_ON,
        CMD_SET_SCAN_INV,
        CMD_REMAP_SEG0,
	CMD_DISPLAY_ON,
        //CMD_DISP_INVERT
};


#define SH1106_WRTYPE_CMD 0
#define SH1106_WRTYPE_DRAM 1

static void gpio_dir_output(struct sh1106_iopin pin)
{
        pin.port->DOESET = (1 << pin.bit);
}

static void gpio_set(struct sh1106_iopin pin, int value)
{
        if (value) {
                pin.port->DOUTSET = (1 << pin.bit);
        } else {
                pin.port->DOUTCLR = (1 << pin.bit);
        }
}

static void sh1106_write
(const struct sh1106_disp *disp, uint8_t write_type,
 const uint8_t *bytes, size_t len)
{
        if (disp->bustype == SH1106_BUS_I2C) {
                uint8_t ctrl = 0;

                if (write_type == SH1106_WRTYPE_DRAM) 
                        ctrl |= (1 << 6);

                if (len == 1)
                        ctrl |= (1 << 7);

                i2c_write(disp->busid, disp->i2c.i2caddr, &ctrl, 1, 1);
                i2c_write(disp->busid, disp->i2c.i2caddr, bytes, len, 1);

        } else if (disp->bustype == SH1106_BUS_SPI) {
                uint16_t discard;

                int a0 = (write_type == SH1106_WRTYPE_CMD ? 0 : 1);

                gpio_set(disp->spi.dc, a0);
                gpio_set(disp->spi.cs, 0);

                for (int i = 0; i < len; i++) {
                        spi_xfer(disp->busid, bytes[i], &discard);
                }

                gpio_set(disp->spi.cs, 1);
                gpio_set(disp->spi.dc, 0);
        }
}

void sh1106_fb_show(const struct sh1106_disp *disp, struct fb *fb)
{
        uint8_t pagebuf[disp->resx];

        for (int page = 0; page < SH1106_PAGES; page++) {
                uint8_t buf[3] = {
                        SH1106_CMD_SETPAGE | page,
                        SH1106_CMD_SETCOL_L | SH1106_COL_OFFS,
                        SH1106_CMD_SETCOL_H
                };

                /* Create page buffer */
                for (int col = 0; col < disp->resx; col++)
                {
                        /* The fb bytes that contain the bits relevant
                         * for col;
                         */

                        uint8_t mask = 0x80 >> (col % 8);
                        int fbyte = col / 8;
                        uint8_t out = 0;

                        for (int row = (page * 8); row < (page * 8) + 8; row++) {
                                int fb_offs = row * fb->stride + fbyte;
                                uint8_t *p = &fb->data[fb_offs];

                                if (*p & mask) {
                                        out |= (1 << (row % 8));
                                }
                        }
                        pagebuf[col] = out;
                }
                                                
                sh1106_write(disp, SH1106_WRTYPE_CMD, buf, 3);
                sh1106_write(disp, SH1106_WRTYPE_DRAM, pagebuf, disp->resx);
        }
}

void sh1106_reset(const struct sh1106_disp *disp)
{
        if (disp->bustype != SH1106_BUS_SPI) {
                return;
        }

        for (int i = 0; i < 2; i++) {
                gpio_set(disp->spi.rst, i);
                for (int t = 0; t < 2000; t++) {
                        __asm("nop");
                };
        }
}

void sh1106_init(const struct sh1106_disp *disp)
{
        if(disp->bustype == SH1106_BUS_SPI) {
                gpio_dir_output(disp->spi.rst);
                gpio_set(disp->spi.rst, 0);

                gpio_dir_output(disp->spi.cs);
                gpio_set(disp->spi.cs, 1);

                gpio_dir_output(disp->spi.dc);
                gpio_set(disp->spi.dc, 0);

                sh1106_reset(disp);
        }

        sh1106_write(disp, SH1106_WRTYPE_CMD, init_commands, sizeof(init_commands));
}

