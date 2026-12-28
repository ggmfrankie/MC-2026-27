/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <sys/types.h>

#define I2C_FREQ_100KHZ 100000
#define I2C_FREQ_400KHZ 400000
#define I2C_FREQ_1MHZ 1000000

int i2c_config(int i2c, int i2c_freq);

int i2c_read(int i2c, uint8_t i2caddr, uint8_t *buf, size_t len, int stop);
int i2c_write(int i2c, uint8_t i2caddr, const uint8_t *data, size_t len, int stop);

/* Compat */
int i2c_send(int i2c, uint8_t i2caddr, const uint8_t *data, size_t len);

