/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma GCC optimize("O3")

#include <stdint.h>
#include <string.h>

#include "framebuffer.h"

/* Required for text rendering */
#include "font5x7.h"

uint32_t fb_dblbuf_enabled()
{
        return FB_USE_DOUBLE_BUFFERING;
}

void fb_setpixel(struct fb *fb, int x, int y, int color)
{
        /* If x, y is not within screen area, we don't do anything */ 
        if (x < 0 || x >= fb->width || y < 0 || y >= fb->height) 
        {
                return;
        }

        /* The framebuffer is horizontally packed. That means,
         *  - Row = y
         *  - Byte = x / 8 (x >> 3)
         *  - Bit = x % 8;
         *
         * The byte offset is thus (y * stride + (x >> 3))
         */

        uint8_t *p = &fb->data[y * fb->stride + (x >> 3)];

        /* Bits are packed MSB first (i.e. x = 0 is Bit 7) */
        uint8_t mask = 0x80 >> (x % 8);

        if (color) {
                *p |= mask;
        } else {
                *p &= ~mask;
        }

        /* Future me: vertical packing if ever supported */
        /*
        if (color) {
                fb[y / 8][x] |= (1 << (y % 8));
        } else {
                fb[y / 8][x] &= ~(1 << (y % 8));
        }*/
}

void fb_clear(struct fb *fb)
{
        memset(fb->data, 0, fb->height * fb->stride);   
}

void fb_test(struct fb *fb)
{
        fb_clear(fb);
        for (int x = 0; x < fb->width; x++)
        {
                for (int y = 0; y < fb->height; y++)
                {
                        fb_setpixel(fb, x, y, x % 2);
                }
        }
}

#define MAX(a, b) (a > b ? a : b)
#define MIN(a, b) (a < b ? a : b)
#define ABS(a) (a >= 0 ? a : -a)

void fb_hline(struct fb *fb, int x0, int x1, int y, int color)
{   
        int x = (x0 < x1 ? x0 : x1);
        int xend = (x1 > x0 ? x1 : x0);

        for (; x <= xend; x++)
        {
                fb_setpixel(fb, x, y, color);
        }

}

void fb_vline(struct fb *fb, int x, int y0, int y1, int color)
{
        int y = (y0 < y1 ? y0 : y1);
        int yend = (y1 > y0 ? y1 : y0);


        for (; y <= yend; y++)
        {
                fb_setpixel(fb, x, y, color);
        }
}

void fb_fillrect(struct fb *fb, int x0, int y0, int x1, int y1, int color)
{
        int y = (y0 < y1 ? y0 : y1);

        for (; y <= y1; y ++)
        {
                fb_hline(fb, x0, x1, y, color);
        }
}

void fb_rect(struct fb *fb, int x0, int y0, int x1, int y1, int color)
{
        fb_hline(fb, x0, x1, y0, color);
        fb_hline(fb, x0, x1, y1, color);
        fb_vline(fb, x0, y0, y1, color);
        fb_vline(fb, x1, y0, y1, color);
}

void fb_line(struct fb *fb, int x0, int y0, int x1, int y1, int color)
{
        int x, y, dx, dy, sx, sy, err;
        int dfast, dslow, stepx, stepy, incx, incy;

        if (y0 == y1)
        {
                fb_hline(fb, x0, x1, y0, color);
                return;
        }

        if (x0 == x1)
        {
                fb_vline(fb, x0, y0, y1, color);
                return;
        }

        dx = x1 - x0;
        dy = y1 - y0;

        if (ABS(dy) > ABS(dx))
        {
                dfast = dy;
                dslow = dx;
                stepy = (dy > 0 ? 1 : -1);
                stepx = 0;
                incx = (dx > 0 ? 1 : -1);
                incy = 0;

        }
        else
        {
                dfast = dx;
                dslow = dy;
                stepx = (dx > 0 ? 1 : -1);
                stepy = 0;
                incx = 0;
                incy = (dy > 0 ? 1 : -1);
        }

        err = ABS(dfast) / 2;

        x = x0;
        y = y0;

        fb_setpixel(fb, x, y, color);

        for (int step = 0; step < ABS(dfast); step++)
        {
                err -= ABS(dslow);
                if (err < 0)
                {
                        x += stepx + incx;
                        y += stepy + incy;
                        err += ABS(dfast);
                }
                else
                {
                        x += stepx;
                        y += stepy;
                }
                fb_setpixel(fb, x, y, color);
        }
}

#define FIXED_FONT_WIDTH 5
#define FIXED_FONT_HEIGHT 7
#define FIXED_LINESPACE 1

void fb_putchar(struct fb *fb, int x, int y, char c, int color)
{
        for (int i = 0; i < FIXED_FONT_WIDTH; i++)
        {
                uint8_t column = font5x7[(c-0x20) * 5 + i];

                for (int j = 0; j < FIXED_FONT_HEIGHT; j++)
                {
                        int px = (color == 1 ? (column & 1) : (~column & 1));
                        fb_setpixel(fb, x + i, y + j, px);
                        column >>= 1;
                }
        }
}

void fb_putstr(struct fb *fb, int x, int y, const char *s, int color)
{
        for (int i = 0; *s != 0; s++, i++)
        {
                /* Get character and draw it */
                fb_putchar(fb, x + i * (FIXED_FONT_WIDTH + 1), y, *s, color);
        }
}

void fb_blit(struct fb *dst, int x, int y, struct fb *src)
{
        for (int row = 0; row < src->height; row++) {
                for (int col = 0; col < src->width; col++) {
                        int offs_s = (row * src->stride) + (col >> 3);
                        int offs_d = ((row + y) * dst->stride) + ((col + x) >> 3);

                        if (src->data[offs_s] & (0x80 >> (col % 8)))
                                fb_setpixel(dst, (x + col), (y + row), 1);
                }
        }
}
