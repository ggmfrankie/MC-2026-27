/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <stdint.h>

#include "mspm0/mspm0g.h"
#include "framebuffer.h"

/* SH1106 configuration */
#define SH1106_PAGES 8
#define SH1106_CTRL_COLS 132
#define SH1106_DISP_COLS 128
#define SH1106_COL_OFFS 2

struct sh1106_iopin {
        volatile struct gpio_regs *port;
        uint8_t bit;
};

/* Display descriptor */
struct sh1106_disp {
#define SH1106_BUS_I2C 1
#define SH1106_BUS_SPI 2
        uint8_t bustype;
        uint8_t busid;
        uint8_t resx;
        uint8_t resy;
#define SH1106_FULLSIZE 1
        uint8_t flags;
        union {
                struct {
                        struct sh1106_iopin cs;
                        struct sh1106_iopin dc;
                        struct sh1106_iopin rst;
                } spi;
                struct {
                        uint32_t i2caddr;
                } i2c;
        };      
};

void sh1106_fb_show(const struct sh1106_disp *disp, struct fb *fb);
void sh1106_reset(const struct sh1106_disp *disp);
void sh1106_init(const struct sh1106_disp *disp);

