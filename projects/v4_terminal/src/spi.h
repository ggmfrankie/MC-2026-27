/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <stdint.h>

void spi_init();
int spi_xfer(int spi, uint16_t txdata, uint16_t *rxbuf);

