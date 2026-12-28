/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <stdint.h>

#define FB_COLS 128
#define FB_PAGES 8 
#define FB_X 128
#define FB_Y 64

#define FB_USE_DOUBLE_BUFFERING 0


/* Framebuffer descriptor */
struct fb {
        int width;
        int height;
        /* Number of bytes between the start of two rows.
         * For a 128x64 monochrome framebuffer with horizontal
         * bit packing:
         *
         * stride = 128 / 8 = 16
         */
        int stride;
        uint8_t *data;
};


uint32_t fb_dblbuf_enabled();

void fb_setpixel(struct fb *fb, int x, int y, int color);
void fb_test(struct fb *fb);
void fb_clear(struct fb *fb);
void fb_fillrect(struct fb *fb, int x0, int y0, int x1, int y1, int color);
void fb_rect(struct fb *fb, int x0, int y0, int x1, int y1, int color);
void fb_line(struct fb *fb, int x0, int y0, int x1, int y1, int color);

void fb_putchar(struct fb *fb, int x, int y, char c, int color);
void fb_putstr(struct fb *fb, int x, int y, const char *s, int color);

void fb_blit(struct fb *dst, int x, int y, struct fb *src);
