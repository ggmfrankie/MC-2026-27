/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#include "mspm0/core.h"
#include "mspm0/mspm0g.h"

#include <stdint.h>

int main()
{
        /* 0x26 is the 'key' that enables write access to 
         * the PWREN register
         */ 
        GPIOA->PWREN = 0x26000001;
        GPIOB->PWREN = 0x26000001;

        /* PINCM encoding: 
         * Bit 18: INENA (Input enable), connects peripheral
         *   input to I/O pin.
         * Bit 7: PC (Peripheral connected), connects peripheral
         *   output to I/O pin.
         * Bits [5..0]: PF (Pin function), selects peripheral (1=GPIO).
         */
        IOMUX->PINCM[PINCM_PA0] = 0x81;
        IOMUX->PINCM[PINCM_PB22] = 0x81;

        GPIOA->DOE |= (1 << 0);
        GPIOB->DOE |= (1 << 22);

        while (1) {
                GPIOA->DOUT ^= 1;
                GPIOB->DOUT ^= (1 << 22);

                for (int i = 0; i < 0xaffff; i++) {
                        ;
                }
        }

        return 0;
}

