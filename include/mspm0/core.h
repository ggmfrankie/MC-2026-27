/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <stdint.h>

/* NVIC */
struct nvic_regs {
        uint32_t ISER;
        uint32_t RESERVED0[31];
        uint32_t ICER;
        uint32_t RESERVED1[31];
        uint32_t ISPR;
        uint32_t RESERVED2[31];
        uint32_t ICPR;
        uint32_t RESERVED3[95];
        uint32_t IP[8];
};

#define NVIC ((volatile struct nvic_regs*)(0xe000e100))

/* System Control Block */
struct scb_regs {
	uint32_t CPUID; 
	uint32_t ICSR; 
	uint32_t VTOR; 
	uint32_t AIRCR; 
	uint32_t SCR; 
	uint32_t CCR; 
	uint32_t RESERVED0;
	uint32_t SHPR2; 
	uint32_t SHPR3; 
};

#define SCB ((volatile struct scb_regs*)(0xe000ed00))

/* SysTick */
/* We use the register names proposed by CMSIS. 
 * See: https://arm-software.github.io/CMSIS_6/latest/Core/regMap_pg.html
 */
struct systick_regs {
        uint32_t CTRL;
        uint32_t LOAD;
        uint32_t VAL;
        uint32_t CALIB;
};

#define SYSTICK ((volatile struct systick_regs*)(0xe000e010))

/* MPU */
struct mpu_regs {
        uint32_t TYPE;
        uint32_t CTRL;
        uint32_t RNR;
        uint32_t RBAR;
        uint32_t RASR;
};

#define MPU ((volatile struct mpu_regs*)(0xe000ed90))

