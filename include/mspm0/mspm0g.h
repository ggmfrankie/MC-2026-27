/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#pragma once

#include <stdint.h>

/* Event registers used by interrupts and the 
 * event management engine */
struct event_regs {
	uint32_t IIDX;
	uint32_t RESERVED0;
	uint32_t IMASK;
	uint32_t RESERVED1;
	uint32_t RIS;
	uint32_t RESERVED2;
	uint32_t MIS;
	uint32_t RESERVED3;
	uint32_t ISET;
	uint32_t RESERVED4;
	uint32_t ICLR;
        uint32_t RESERVED5;
};


/* ADC */
struct adc_regs {
	uint32_t RESERVED0[256];
	uint32_t FSUB_0;
	uint32_t RESERVED1[16];
	uint32_t FPUB_1;
	uint32_t RESERVED2[238];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t CLKCFG;
	uint32_t RESERVED3[2];
	uint32_t RSTSTAT;
	uint32_t RESERVED4[514];
        struct event_regs CPU_INT;
	struct event_regs GEN_EVENT;
	struct event_regs DMA_TRIG;
	uint32_t RESERVED5[12];
	uint32_t EVT_MODE;
	uint32_t RESERVED6[6];
	uint32_t DESC;
	uint32_t CTL0;
	uint32_t CTL1;
	uint32_t CTL2;
	uint32_t RESERVED7;
	uint32_t CLKFREQ;
	uint32_t SCOMP0;
	uint32_t SCOMP1;
	uint32_t RESERVED8[11];
	uint32_t WCLOW;
	uint32_t RESERVED9;
	uint32_t WCHIGH;
	uint32_t RESERVED10[3];
	uint32_t FIFODATA;
	uint32_t RESERVED11[7];
	uint32_t MEMCTL[24];
	uint32_t RESERVED12[40];
	uint32_t MEMRES[24];
	uint32_t RESERVED13[24];
	uint32_t STATUS;
};

#define ADC0 ((volatile struct adc_regs *) 0x40000000)
#define ADC1 ((volatile struct adc_regs *) 0x40002000)


/* AES */
struct aes_regs {
	uint32_t RESERVED0[512];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t RESERVED1[3];
	uint32_t RSTSTAT;
	uint32_t RESERVED2[512];
	uint32_t PDBGCTL;
	uint32_t RESERVED3;
	struct event_regs CPU_INT;
	struct event_regs DMA_TRIG0;
	struct event_regs DMA_TRIG1;
	struct event_regs DMA_TRIG2;
	uint32_t EVT_MODE;
	uint32_t RESERVED4[7];
	uint32_t AESACTL0;
	uint32_t AESACTL1;
	uint32_t AESASTAT;
	uint32_t AESAKEY;
	uint32_t AESADIN;
	uint32_t AESADOUT;
	uint32_t AESAXDIN;
	uint32_t AESAXIN; 
};

#define AES ((volatile struct aes_regs *) 0x40442000)

/* CAN */
struct can_regs {
        uint32_t RESERVED0[6656];
        uint32_t PWREN;
        uint32_t RSTCTL;
        uint32_t RESERVED1[3];
        uint32_t RSTSTAT;
        uint32_t RESERVED2[506];
        uint32_t MCAN_CREL;
        uint32_t MCAN_ENDN;
        uint32_t RESERVED3;
        uint32_t MCAN_DBTP;
        uint32_t MCAN_TEST;
        uint32_t MCAN_RWD;
        uint32_t MCAN_CCCR;
        uint32_t MCAN_NBTP;
        uint32_t MCAN_TSCC;
        uint32_t MCAN_TSCV;
        uint32_t MCAN_TOCC;
        uint32_t MCAN_TOCV;
        uint32_t RESERVED4[4];
        uint32_t MCAN_ECR;
        uint32_t MCAN_PSR;
        uint32_t MCAN_TDCR;
        uint32_t RESERVED5;
        uint32_t MCAN_IR;
        uint32_t MCAN_IE;
        uint32_t MCAN_ILS;
        uint32_t MCAN_ILE;
        uint32_t RESERVED6[8];
        uint32_t MCAN_GFC;
        uint32_t MCAN_SIDFC;
        uint32_t MCAN_XIDFC;
        uint32_t RESERVED7;
        uint32_t MCAN_XIDAM;
        uint32_t MCAN_HPMS;
        uint32_t MCAN_NDAT1;
        uint32_t MCAN_NDAT2;
        uint32_t MCAN_RXF0C;
        uint32_t MCAN_RXF0S;
        uint32_t MCAN_RXF0A;
        uint32_t MCAN_RXBC;
        uint32_t MCAN_RXF1C;
        uint32_t MCAN_RXF1S;
        uint32_t MCAN_RXF1A;
        uint32_t MCAN_RXESC;
        uint32_t MCAN_TXBC;
        uint32_t MCAN_TXFQS;
        uint32_t MCAN_TXESC;
        uint32_t MCAN_TXBRP;
        uint32_t MCAN_TXBAR;
        uint32_t MCAN_TXBCR;
        uint32_t MCAN_TXBTO;
        uint32_t MCAN_TXBCF;
        uint32_t MCAN_TXBTIE;
        uint32_t MCAN_TXBCIE;
        uint32_t RESERVED8[2];
        uint32_t MCAN_TXEFC;
        uint32_t MCAN_TXEFS;
        uint32_t MCAN_TXEFA;
        uint32_t RESERVED9[65];
        uint32_t MCANSS_PID;
        uint32_t MCANSS_CTRL;
        uint32_t MCANSS_STAT;
        uint32_t MCANSS_ICS;
        uint32_t MCANSS_IRS;
        uint32_t MCANSS_IECS;
        uint32_t MCANSS_IE;
        uint32_t MCANSS_IES;
        uint32_t MCANSS_EOI;
        uint32_t MCANSS_EXT_TS_PRESCALER;
        uint32_t MCANSS_EXT_TS_UNSERVICED_INTR_CNTR;
        uint32_t RESERVED10[117];
        uint32_t MCANERR_REV;
        uint32_t RESERVED11;
        uint32_t MCANERR_VECTOR;
        uint32_t MCANERR_STAT;
        uint32_t MCANERR_WRAP_REV;
        uint32_t MCANERR_CTRL;
        uint32_t MCANERR_ERR_CTRL1;
        uint32_t MCANERR_ERR_CTRL2;
        uint32_t MCANERR_ERR_STAT1;
        uint32_t MCANERR_ERR_STAT2;
        uint32_t MCANERR_ERR_STAT3;
        uint32_t RESERVED12[4];
        uint32_t MCANERR_SEC_EOI;
        uint32_t MCANERR_SEC_STATUS;
        uint32_t RESERVED13[15];
        uint32_t MCANERR_SEC_ENABLE_SET;
        uint32_t RESERVED14[15];
        uint32_t MCANERR_SEC_ENABLE_CLR;
        uint32_t RESERVED15[30];
        uint32_t MCANERR_DED_EOI;
        uint32_t MCANERR_DED_STATUS;
        uint32_t RESERVED16[15];
        uint32_t MCANERR_DED_ENABLE_SET;
        uint32_t RESERVED17[15];
        uint32_t MCANERR_DED_ENABLE_CLR;
        uint32_t RESERVED18[15];
        uint32_t MCANERR_AGGR_ENABLE_SET;
        uint32_t MCANERR_AGGR_ENABLE_CLR;
        uint32_t MCANERR_AGGR_STATUS_SET;
        uint32_t MCANERR_AGGR_STATUS_CLR;
        uint32_t RESERVED19[132];
        struct event_regs CPU_INT;
        uint32_t RESERVED20[36];
        uint32_t EVT_MODE;
        uint32_t RESERVED21[6];
        uint32_t DESC;
        uint32_t MCANSS_CLKEN;
        uint32_t MCANSS_CLKDIV;
        uint32_t MCANSS_CLKCTL;
        uint32_t MCANSS_CLKSTS;
};

#define CAN ((volatile struct can_regs *) 0x40508000)

/* COMP */
struct comp_regs {
	uint32_t RESERVED0[256];
	uint32_t FSUB_0;
	uint32_t FSUB_1;
	uint32_t RESERVED1[15];
	uint32_t FPUB_1;
	uint32_t RESERVED2[238];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t CLKCFG;
	uint32_t RESERVED3[2];
	uint32_t RSTSTAT;
	uint32_t RESERVED4[514];
	struct event_regs CPU_INT;
	struct event_regs GEN_EVENT;
	uint32_t RESERVED6[24];
	uint32_t EVT_MODE;
	uint32_t RESERVED7[6];
	uint32_t DESC;
	uint32_t CTL0;
	uint32_t CTL1;
	uint32_t CTL2;
	uint32_t CTL3;
	uint32_t RESERVED8[4];
	uint32_t STATUS;
};

#define COMP0 ((volatile struct comp_regs *) 0x40008000)
#define COMP1 ((volatile struct comp_regs *) 0x4000a000)
#define COMP2 ((volatile struct comp_regs *) 0x4000c000)

/* CPU sub system */
struct cpuss_regs {
        uint32_t RESRVD0[1080];
        uint32_t EVT_MODE;
        uint32_t RESRVD1[6];
        uint32_t DESC;
        struct event_regs INTGRP[2];
        uint32_t RESRVD2[105];
        uint32_t CTL;
};

#define CPUSS ((volatile struct cpuss_regs *) 0x40400000)

/* crc_regs.h
 * MSPM0 CRC device registers
 */

struct crc_regs {
	volatile uint32_t RESERVED0[512];
	volatile uint32_t PWREN;
	volatile uint32_t RSTCTL;
	volatile uint32_t RESERVED1[3];
	volatile uint32_t RSTSTAT;
	volatile uint32_t RESERVED2[507];
	volatile uint32_t CLKSEL;
	volatile uint32_t RESERVED3[61];
	volatile uint32_t DESC;
	volatile uint32_t CRCCTRL;
	volatile uint32_t CRCSEED;
	volatile uint32_t CRCIN;
	volatile uint32_t CRCOUT;
	volatile uint32_t RESERVED4[444];
	volatile uint32_t CRCIN_IDX[512];
};

#define CRC ((volatile struct crc_regs *) 0x40440000)

/* dac_regs.h
 * MSPM0 DAC device registers
 */

struct dac_gprcm_regs {
};

struct dac_regs {
        uint32_t RESERVED0[256];
        uint32_t FSUB_0;
        uint32_t RESERVED1[16];
        uint32_t FPUB_1;
        uint32_t RESERVED2[238];
        uint32_t PWREN;
        uint32_t RSTCTL;
        uint32_t RESERVED3[3];
        uint32_t RSTSTAT;
        uint32_t RESERVED4[514];
        struct event_regs CPU_INT;
        struct event_regs GEN_EVENT;
        uint32_t RESERVED5[24];
        uint32_t EVT_MODE;
        uint32_t RESERVED6[6];
        uint32_t DESC;
        uint32_t CTL0;
        uint32_t RESERVED7[3];
        uint32_t CTL1;
        uint32_t RESERVED8[3];
        uint32_t CTL2;
        uint32_t RESERVED9[3];
        uint32_t CTL3;
        uint32_t RESERVED10[3];
        uint32_t CALCTL;
        uint32_t RESERVED11[7];
        uint32_t CALDATA;
        uint32_t RESERVED12[39];
        uint32_t DATA0;
};

#define DAC ((volatile struct dac_regs *) 0x40018000)

/* dma_regs.h
 * MSPM0 DMA device registers
 */

struct dma_chan_regs {
	uint32_t DMACTL;
	uint32_t DMASA;
	uint32_t DMADA;
	uint32_t DMASZ;
};

struct dma_trig_regs {
	uint32_t DMATCTL;
};

struct dma_regs {
	uint32_t RESERVED0[256];
	uint32_t FSUB_0;
	uint32_t FSUB_1;
	uint32_t RESERVED1[15];
	uint32_t FPUB_1;
	uint32_t RESERVED2[756];
	uint32_t PDBGCTL;
	uint32_t RESERVED3;
	struct event_regs CPU_INT;
	struct event_regs GEN_EVENT;
	uint32_t RESERVED4[24];
	uint32_t EVT_MODE;
	uint32_t RESERVED5[6];
	uint32_t DESC;
	uint32_t DMAPRIO;
	uint32_t RESERVED6[3];
	struct dma_trig_regs DMATRIG[16];
	uint32_t RESERVED7[44];
	struct dma_chan_regs DMACHAN[16];
};

#define DMA ((volatile struct dma_regs *) 0x4042a000)

/* flashctl_regs.h
 * MSPM0 Flash control registers
 */

struct nvm_regs {
        volatile uint32_t RESERVED0[1032];
        struct event_regs CPU_INT;
        volatile uint32_t RESERVED1[36];
        volatile uint32_t EVT_MODE;
        volatile uint32_t RESERVED2[6];
        volatile uint32_t DESC;
        volatile uint32_t CMDEXEC;
        volatile uint32_t CMDTYPE;
        volatile uint32_t CMDCTL;
        volatile uint32_t RESERVED3[5];
        volatile uint32_t CMDADDR;
        volatile uint32_t CMDBYTEN;
        volatile uint32_t RESERVED4;
        volatile uint32_t CMDDATAINDEX;
        volatile uint32_t CMDDATA0;
        volatile uint32_t CMDDATA1;
        volatile uint32_t CMDDATA2;
        volatile uint32_t CMDDATA3;
        volatile uint32_t CMDDATA4;
        volatile uint32_t CMDDATA5;
        volatile uint32_t CMDDATA6;
        volatile uint32_t CMDDATA7;
        volatile uint32_t CMDDATA8;
        volatile uint32_t CMDDATA9;
        volatile uint32_t CMDDATA10;
        volatile uint32_t CMDDATA11;
        volatile uint32_t CMDDATA12;
        volatile uint32_t CMDDATA13;
        volatile uint32_t CMDDATA14;
        volatile uint32_t CMDDATA15;
        volatile uint32_t CMDDATA16;
        volatile uint32_t CMDDATA17;
        volatile uint32_t CMDDATA18;
        volatile uint32_t CMDDATA19;
        volatile uint32_t CMDDATA20;
        volatile uint32_t CMDDATA21;
        volatile uint32_t CMDDATA22;
        volatile uint32_t CMDDATA23;
        volatile uint32_t CMDDATA24;
        volatile uint32_t CMDDATA25;
        volatile uint32_t CMDDATA26;
        volatile uint32_t CMDDATA27;
        volatile uint32_t CMDDATA28;
        volatile uint32_t CMDDATA29;
        volatile uint32_t CMDDATA30;
        volatile uint32_t CMDDATA31;
        volatile uint32_t CMDDATAECC0;
        volatile uint32_t CMDDATAECC1;
        volatile uint32_t CMDDATAECC2;
        volatile uint32_t CMDDATAECC3;
        volatile uint32_t CMDDATAECC4;
        volatile uint32_t CMDDATAECC5;
        volatile uint32_t CMDDATAECC6;
        volatile uint32_t CMDDATAECC7;
        volatile uint32_t CMDWEPROTA;
        volatile uint32_t CMDWEPROTB;
        volatile uint32_t CMDWEPROTC;
        volatile uint32_t RESERVED5[13];
        volatile uint32_t CMDWEPROTNM;
        volatile uint32_t CMDWEPROTTR;
        volatile uint32_t CMDWEPROTEN;
        volatile uint32_t RESERVED6[101];
        volatile uint32_t CFGCMD;
        volatile uint32_t CFGPCNT;
        volatile uint32_t RESERVED7[6];
        volatile uint32_t STATCMD;
        volatile uint32_t STATADDR;
        volatile uint32_t STATPCNT;
        volatile uint32_t STATMODE;
        volatile uint32_t RESERVED8[4];
        volatile uint32_t GBLINFO0;
        volatile uint32_t GBLINFO1;
        volatile uint32_t GBLINFO2;
        volatile uint32_t RESERVED14;
        volatile uint32_t BANK0INFO0;
        volatile uint32_t BANK0INFO1;
        volatile uint32_t RESERVED9[2];
        volatile uint32_t BANK1INFO0;
        volatile uint32_t BANK1INFO1;
        volatile uint32_t RESERVED10[2];
        volatile uint32_t BANK2INFO0;
        volatile uint32_t BANK2INFO1;
        volatile uint32_t RESERVED11[2];
        volatile uint32_t BANK3INFO0;
        volatile uint32_t BANK3INFO1;
        volatile uint32_t RESERVED12[2];
        volatile uint32_t BANK4INFO0;
        volatile uint32_t BANK4INFO1;
};

#define NVM ((volatile struct *) 0x400cd000)

/* gpio.h
 * MSPM0 GPIO device registers 
 */

struct gpio_gprcm_regs {
};

struct gpio_regs {
        uint32_t RESERVED0[256];
        uint32_t FSUB_0;
        uint32_t FSUB_1;
        uint32_t RESERVED1[15];
        uint32_t FPUB_0;
        uint32_t FPUB_1;
        uint32_t RESERVED2[237];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t RESERVED3[3];
	uint32_t RSTSTAT;
        uint32_t RESERVED4[510];
        uint32_t CLKOVR;
        uint32_t RESERVED5;
        uint32_t PDBGCTL;
        uint32_t RESERVED6;
        struct event_regs CPU_INT;
        struct event_regs GEN_EVENT0;
        struct event_regs GEN_EVENT1;
        uint32_t RESERVED7[12];
        uint32_t EVT_MODE;
        uint32_t RESERVED8[6];
        uint32_t DESC;
        uint32_t RESERVED9[64];
        uint32_t DOUT3_0;
        uint32_t DOUT7_4;
        uint32_t DOUT11_8;
        uint32_t DOUT15_12;
        uint32_t DOUT19_16;
        uint32_t DOUT23_20;
        uint32_t DOUT27_24;
        uint32_t DOUT31_28;
        uint32_t RESERVED10[24];
        uint32_t DOUT;
        uint32_t RESERVED11[3];
        uint32_t DOUTSET;
        uint32_t RESERVED12[3];
        uint32_t DOUTCLR;
        uint32_t RESERVED13[3];
        uint32_t DOUTTGL;
        uint32_t RESERVED14[3];
        uint32_t DOE;
        uint32_t RESERVED15[3];
        uint32_t DOESET;
        uint32_t RESERVED16[3];
        uint32_t DOECLR;
        uint32_t RESERVED17[7];
        uint32_t DIN3_0;
        uint32_t DIN7_4;
        uint32_t DIN11_8;
        uint32_t DIN15_12;
        uint32_t DIN19_16;
        uint32_t DIN23_20;
        uint32_t DIN27_24;
        uint32_t DIN31_28;
        uint32_t RESERVED18[24];
        uint32_t DIN;
        uint32_t RESERVED19[3];
        uint32_t POLARITY15_0;
        uint32_t RESERVED20[3];
        uint32_t POLARITY31_16;
        uint32_t RESERVED21[23];
        uint32_t CTL;
        uint32_t FASTWAKE;
        uint32_t RESERVED22[62];
        uint32_t SUB0CFG;
        uint32_t RESERVED23;
        uint32_t FILTEREN15_0;
        uint32_t FILTEREN31_16;
        uint32_t DMAMASK;
        uint32_t RESERVED24[3];
        uint32_t SUB1CFG;
};

#define GPIOA ((volatile struct gpio_regs *) 0x400a0000)
#define GPIOB ((volatile struct gpio_regs *) 0x400a2000)

/* gptimer_regs.h
 * MSPM0 GPTIMER device registers
 */

struct gptimer_regs {
	uint32_t RESERVED0[256];
	uint32_t FSUB_0;
	uint32_t FSUB_1;
	uint32_t RESERVED1[15];
	uint32_t FPUB_0;
	uint32_t FPUB_1;
	uint32_t RESERVED2[237];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t RESERVED3[3];
	uint32_t RSTSTAT;
	uint32_t RESERVED4[506];
	uint32_t CLKDIV;
	uint32_t RESERVED5;
	uint32_t CLKSEL;
	uint32_t RESERVED6[3];
	uint32_t PDBGCTL;
	uint32_t RESERVED7;
	struct event_regs CPU_INT;
	struct event_regs GEN_EVENT0;
	struct event_regs GEN_EVENT1;
	uint32_t RESERVED8[12];
	uint32_t EVT_MODE;
	uint32_t RESERVED9[6];
	uint32_t DESC;
	uint32_t CCPD;
	uint32_t ODIS;
	uint32_t CCLKCTL;
	uint32_t CPS;
	uint32_t CPSV;
	uint32_t CTTRIGCTL;
	uint32_t RESERVED10;
	uint32_t CTTRIG;
	uint32_t FSCTL;
	uint32_t GCTL;
	uint32_t RESERVED11[438];
	uint32_t CTR;
	uint32_t CTRCTL;
	uint32_t LOAD;
	uint32_t RESERVED12;
	uint32_t CC_01[2];
	uint32_t CC_23[2];
	uint32_t CC_45[2];
	uint32_t RESERVED13[2];
	uint32_t CCCTL_01[2];
	uint32_t CCCTL_23[2];
	uint32_t CCCTL_45[2];
	uint32_t RESERVED14[2];
	uint32_t OCTL_01[2];
	uint32_t OCTL_23[2];
	uint32_t RESERVED15[4];
	uint32_t CCACT_01[2];
	uint32_t CCACT_23[2];
	uint32_t IFCTL_01[2];
	uint32_t IFCTL_23[2];
	uint32_t RESERVED16[4];
	uint32_t PL;
	uint32_t DBCTL;
	uint32_t RESERVED17[2];
	uint32_t TSEL;
	uint32_t RC;
	uint32_t RCLD;
	uint32_t QDIR;
	uint32_t RESERVED18[4];
	uint32_t FCTL;
	uint32_t FIFCTL;
};

#define TIMG0 ((volatile struct gptimer_regs *) 0x40084000)
#define TIMG6 ((volatile struct gptimer_regs *) 0x40868000)
#define TIMG7 ((volatile struct gptimer_regs *) 0x4086a000)
#define TIMG8 ((volatile struct gptimer_regs *) 0x40090000)
#define TIMG12 ((volatile struct gptimer_regs *) 0x40870000)

#define TIMA0 ((volatile struct gptimer_regs *) 0x40860000)
#define TIMA1 ((volatile struct gptimer_regs *) 0x40862000)

/* i2c_regs.h
 * MSPM0 I2C device registers
 */

struct i2c_slave_regs {
	uint32_t SOAR;
	uint32_t SOAR2;
	uint32_t SCTR;
	uint32_t SSR;
	uint32_t SRXDATA;
	uint32_t STXDATA;
	uint32_t SACKCTL;
	uint32_t SFIFOCTL;
	uint32_t SFIFOSR;
	uint32_t TARGET_PECCTL;
	uint32_t TARGET_PECSR;
};

struct i2c_master_regs {
	uint32_t MSA;
	uint32_t MCTR;
	uint32_t MSR;
	uint32_t MRXDATA;
	uint32_t MTXDATA;
	uint32_t MTPR;
	uint32_t MCR;
	uint32_t RESERVED0[2];
	uint32_t MBMON;
	uint32_t MFIFOCTL;
	uint32_t MFIFOSR;
	uint32_t CONTROLLER_I2CPECCTL;
	uint32_t CONTROLLER_PECSR;
};

struct i2c_regs {
	uint32_t RESERVED0[512];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t CLKCFG;
	uint32_t RESERVED1[2];
	uint32_t RSTSTAT;
	uint32_t RESERVED2[506];
	uint32_t CLKDIV;
	uint32_t CLKSEL;
	uint32_t RESERVED3[4];
	uint32_t PDBGCTL;
	uint32_t RESERVED4;
	struct event_regs CPU_INT;
	struct event_regs DMA_TRIG1;
	struct event_regs DMA_TRIG0;
	uint32_t RESERVED5[12];
	uint32_t EVT_MODE;
	uint32_t INTCTL;
	uint32_t RESERVED6[5];
	uint32_t DESC;
	uint32_t RESERVED7[64];
	uint32_t GFCTL;
	uint32_t TIMEOUT_CTL;
	uint32_t TIMEOUT_CNT;
	uint32_t RESERVED8;
	struct i2c_master_regs MASTER;
	uint32_t RESERVED10[2];
	struct i2c_slave_regs SLAVE;
};

#define I2C0 ((volatile struct i2c_regs *) 0x400f0000)
#define I2C1 ((volatile struct i2c_regs *) 0x400f2000)

/* iomux_regs.h
 * MSPM0 IOMUX device registers
 */

struct iomux_regs {
	uint32_t RESERVED0;
	uint32_t PINCM[251];
};

#define IOMUX ((volatile struct iomux_regs *) 0x40428000)

/* GPIO Pin to PINCM register mapping.
 * NOTE: Register index is (PINCMx - 1), so PINCM1 is index 0.
 */
enum IOMUX_PIN {
	PINCM_PA0 = 0,
	PINCM_PA1 = 1,
	PINCM_PA2 = 6,
	PINCM_PA3 = 7,
	PINCM_PA4 = 8,
	PINCM_PA5 = 9,
	PINCM_PA6 = 10,
	PINCM_PA7 = 13,
	PINCM_PA8 = 18,
	PINCM_PA9 = 19,
	PINCM_PA10 = 20,
	PINCM_PA11 = 21,
	PINCM_PA12 = 33,
	PINCM_PA13 = 34,
	PINCM_PA14 = 35,
	PINCM_PA15 = 36,
	PINCM_PA16 = 37,
	PINCM_PA17 = 38,
	PINCM_PA18 = 39,
	PINCM_PA19 = 40,
	PINCM_PA20 = 41,
	PINCM_PA21 = 45,
	PINCM_PA22 = 46,
	PINCM_PA23 = 52,
	PINCM_PA24 = 53,
	PINCM_PA25 = 54,
	PINCM_PA26 = 58,
	PINCM_PA27 = 59,
	PINCM_PA28 = 2,
	PINCM_PA29 = 3,
	PINCM_PA30 = 4,
	PINCM_PA31 = 5,
	PINCM_PB0 = 11,
	PINCM_PB1 = 12,
	PINCM_PB2 = 14,
	PINCM_PB3 = 15,
	PINCM_PB4 = 16,
	PINCM_PB5 = 17,
	PINCM_PB6 = 22,
	PINCM_PB7 = 23,
	PINCM_PB8 = 24,
	PINCM_PB9 = 25,
	PINCM_PB10 = 26,
	PINCM_PB11 = 27,
	PINCM_PB12 = 28,
	PINCM_PB13 = 29,
	PINCM_PB14 = 30,
	PINCM_PB15 = 31,
	PINCM_PB16 = 32,
	PINCM_PB17 = 42,
	PINCM_PB18 = 43,
	PINCM_PB19 = 44,
	PINCM_PB20 = 47,
	PINCM_PB21 = 48,
	PINCM_PB22 = 49,
	PINCM_PB23 = 50,
	PINCM_PB24 = 51,
	PINCM_PB25 = 55,
	PINCM_PB26 = 56,
	PINCM_PB27 = 57
};

/* mathacl_regs.h
 * MSPM0 MATHACL device registers
 */

struct mathacl_regs {
        uint32_t RESERVED0[512];
        uint32_t PWREN;
        uint32_t RSTCTL;
        uint32_t RESERVED1[3];
        uint32_t RSTSTAT;
        uint32_t RESERVED2[570];
        uint32_t CTL;
        uint32_t RESERVED3[5];
        uint32_t OP2;
        uint32_t OP1;
        uint32_t RES1;
        uint32_t RES2;
        uint32_t RESERVED4[2];
        uint32_t STATUS;
        uint32_t RESERVED5[3];
        uint32_t STATUSCLR;
};

#define MACL ((volatile struct mathacl_regs *) 0x40410000)

/* opamp_regs.h
 * MSPM0 OPAMP device registers
 */

struct opamp_regs {
        uint32_t RESERVED0[512];
        uint32_t PWREN;
        uint32_t RSTCTL;
        uint32_t RESERVED1[3];
        uint32_t RSTSTAT;
        uint32_t RESERVED2[510];
        uint32_t CLKOVR;
        uint32_t RESERVED3[2];
        uint32_t PWRCTL;
        uint32_t RESERVED4[56];
        uint32_t CTL;
        uint32_t CFGBASE;
        uint32_t CFG;
        uint32_t RESERVED5[3];
        uint32_t STATUS;
};

#define OPAMP0 ((volatile struct opamp_regs *) 0x40020000)
#define OPAMP1 ((volatile struct opamp_regs *) 0x40022000)

/* rtc_regs.h
 * MSPM0 RTC device registers
 */

struct rtc_regs {
        uint32_t RESERVED0[273];
        uint32_t FPUB_0;                            
        uint32_t RESERVED1[238];
        uint32_t PWREN;                             
        uint32_t RSTCTL;                            
        uint32_t CLKCFG;                            
        uint32_t RESERVED2[2];
        uint32_t RSTSTAT;                              
        uint32_t RESERVED3[507];
        uint32_t CLKSEL;                            
        uint32_t RESERVED4[6];
        struct event_regs CPU_INT;                           
        /* Note: GEN_EVENT registers have a different layout
         * than struct event_regs. That is why they are
         * defined separately here.
         */
        struct {
                uint32_t IIDX;                              
                uint32_t IMASK;                             
                uint32_t RIS;                               
                uint32_t MIS;                               
                uint32_t ISET;                              
                uint32_t ICLR;                              
        } GEN_EVENT;                         
        uint32_t RESERVED5[30];
        uint32_t EVT_MODE;                          
        uint32_t RESERVED6[6];
        uint32_t DESC;                              
        uint32_t CLKCTL;                            
        uint32_t DBGCTL;                            
        uint32_t CTL;                               
        uint32_t STA;                               
        uint32_t CAL;                               
        uint32_t TCMP;                              
        uint32_t SEC;                               
        uint32_t MIN;                               
        uint32_t HOUR;                              
        uint32_t DAY;                               
        uint32_t MON;                               
        uint32_t YEAR;                              
        uint32_t A1MIN;                             
        uint32_t A1HOUR;                            
        uint32_t A1DAY;                             
        uint32_t A2MIN;                             
        uint32_t A2HOUR;                            
        uint32_t A2DAY;                             
        uint32_t PSCTL;                             
        uint32_t EXTPSCTL;                          
        uint32_t TSSEC;                             
        uint32_t TSMIN;                             
        uint32_t TSHOUR;                            
        uint32_t TSDAY;                             
        uint32_t TSMON;                             
        uint32_t TSYEAR;                            
        uint32_t TSSTAT;                            
        uint32_t TSCTL;                             
        uint32_t TSCLR;                             
        uint32_t LFSSRST;                           
        uint32_t RTCLOCK;                           
};

#define RTC ((volatile struct rtc_regs *) 0x40094000)

/* spi_regs.h
 * MSPM0 SPI device registers 
 */

struct spi_regs {
	uint32_t RESERVED0[512];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t CLKCFG;
	uint32_t RESERVED1[2];
	uint32_t RSTSTAT;
	uint32_t RESERVED2[506];
	uint32_t CLKDIV;
	uint32_t CLKSEL;
	uint32_t RESERVED3[4];
	uint32_t PDBGCTL;
	uint32_t RESERVED4;
	struct event_regs CPU_INT;
	struct event_regs DMA_TRIG_RX;
	struct event_regs DMA_TRIG_TX;
	uint32_t RESERVED5[12];
	uint32_t EVT_MODE;
	uint32_t INTCTL;
	uint32_t RESERVED6[6];
	uint32_t CTL0;
	uint32_t CTL1;
	uint32_t CLKCTL;
	uint32_t IFLS;
	uint32_t STATUS;
	uint32_t RESERVED7[7];
	uint32_t RXDATA;
	uint32_t RESERVED8[3];
	uint32_t TXDATA;
};

#define SPI0 ((volatile struct spi_regs *) 0x40468000)
#define SPI1 ((volatile struct spi_regs *) 0x4046a000)

 /* MSPM0 SYSCTL registers
 */

struct sysctrl_regs {
        uint32_t RESERVED0[1032];
        struct event_regs CPU_INT;
        struct {
                uint32_t NMIIIDX;                           
                uint32_t RESERVED7[3];
                uint32_t NMIRIS;                            
                uint32_t RESERVED8[3];
                uint32_t NMIISET;                           
                uint32_t RESERVED9;
                uint32_t NMIICLR;                           

        } NMI_INT;
        uint32_t RESERVED10[33];
        uint32_t SYSOSCCFG;                         
        uint32_t MCLKCFG;                           
        uint32_t HSCLKEN;                           
        uint32_t HSCLKCFG;                          
        uint32_t HFCLKCLKCFG;                       
        uint32_t LFCLKCFG;                          
        uint32_t RESERVED11[2];
        uint32_t SYSPLLCFG0;                        
        uint32_t SYSPLLCFG1;                        
        uint32_t SYSPLLPARAM0;                      
        uint32_t SYSPLLPARAM1;                      
        uint32_t RESERVED12[2];
        uint32_t GENCLKCFG;                         
        uint32_t GENCLKEN;                          
        uint32_t PMODECFG;                          
        uint32_t RESERVED13[3];
        uint32_t FCC;                               
        uint32_t RESERVED14[7];
        uint32_t SYSOSCTRIMUSER;                    
        uint32_t RESERVED15;
        uint32_t SRAMBOUNDARY;                      
        uint32_t RESERVED16;
        uint32_t SYSTEMCFG;                         
        uint32_t RESERVED17[31];
        uint32_t WRITELOCK;                         
        uint32_t CLKSTATUS;                         
        uint32_t SYSSTATUS;                         
        uint32_t DEDERRADDR;                        
        uint32_t RESERVED18[4];
        uint32_t RSTCAUSE;                          
        uint32_t RESERVED19[55];
        uint32_t RESETLEVEL;                        
        uint32_t RESETCMD;                          
        uint32_t BORTHRESHOLD;                      
        uint32_t BORCLRCMD;                         
        uint32_t SYSOSCFCLCTL;                      
        uint32_t LFXTCTL;                           
        uint32_t EXLFCTL;                           
        uint32_t SHDNIOREL;                         
        uint32_t EXRSTPIN;                          
        uint32_t SYSSTATUSCLR;                      
        uint32_t SWDCFG;                            
        uint32_t FCCCMD;                            
        uint32_t RESERVED20[20];
        uint32_t PMUOPAMP;                          
        uint32_t RESERVED21[31];
        uint32_t SHUTDNSTORE0;                      
        uint32_t SHUTDNSTORE1;                      
        uint32_t SHUTDNSTORE2;                      
        uint32_t SHUTDNSTORE3;                      
};

#define SYSCTRL ((volatile struct sysctrl_regs *) 0x400af000)

/* trng_regs.h
 * MSPM0 TRNG device registers
 */

struct trng_regs {
        uint32_t RESERVED0[512];
        uint32_t PWREN;                             
        uint32_t RSTCTL;                            
        uint32_t RESERVED1[3];
        uint32_t RSTSTAT;                              
        uint32_t RESERVED2[514];
        struct event_regs CPU_INT;                           
        uint32_t RESERVED3[43];
        uint32_t DESC;                              
        uint32_t CTL;                               
        uint32_t STATUS;                              
        uint32_t DATA_CAPTURE;                      
        uint32_t TEST_RESULTS;                      
        uint32_t CLKDIVIDE;                         
};

#define TRNG ((volatile struct trng_regs *) 0x40444000)

/* uart_regs.h 
 * MSPM0 UART device registers
 */

struct uart_regs {
	uint32_t RESERVED0[512];
	uint32_t PWREN;
	uint32_t RSTCTL;
	uint32_t CLKCFG;
	uint32_t RESERVED1[2];
	uint32_t RSTSTAT;
	uint32_t RESERVED2[506];
	uint32_t CLKDIV;
	uint32_t RESERVED3;
	uint32_t CLKSEL;
	uint32_t RESERVED4[3];
	uint32_t PDBGCTL;
	uint32_t RESERVED5;
	struct event_regs CPU_INT;
	struct event_regs DMA_TRIG_RX;
	struct event_regs DMA_TRIG_TX;
	uint32_t RESERVED6[12];
	uint32_t EVT_MODE;
	uint32_t INTCTL;
	uint32_t RESERVED7[6];
	uint32_t CTL0;
	uint32_t LCRH;
	uint32_t STATUS;
	uint32_t IFLS;
	uint32_t IBRD;
	uint32_t FBRD;
	uint32_t GFCTL;
	uint32_t RESERVED8;
	uint32_t TXDATA;
	uint32_t RXDATA;
	uint32_t RESERVED9[2];
	uint32_t LINCNT;
	uint32_t LINCTL;
	uint32_t LINC0;
	uint32_t LINC1;
	uint32_t IRCTL;
	uint32_t RESERVED10;
	uint32_t AMASK;
	uint32_t ADDR;
	uint32_t RESERVED11[4];
	uint32_t CLKDIV2;
};

#define UART0 ((volatile struct uart_regs *) 0x40108000)
#define UART1 ((volatile struct uart_regs *) 0x40100000)
#define UART2 ((volatile struct uart_regs *) 0x40102000)

/* vref_regs.h
 * MSPM0 VREF device registers
 */

struct vref_regs {
        uint32_t RESERVED0[512];
        uint32_t PWREN;
        uint32_t RSTCTL;
        uint32_t RESERVED1[3];
        uint32_t RSTSTAT;
        uint32_t RESERVED2[506];
        uint32_t CLKDIV;
        uint32_t RESERVED3;
        uint32_t CLKSEL;
        uint32_t RESERVED4[61];
        uint32_t CTL0;
        uint32_t CTL1;
        uint32_t CTL2;
};

#define VREF ((volatile struct vref_regs *) 0x40030000)

/* wuc_regs.h
 * MSPM0 WIC device registers
 */

struct wuc_regs {
        uint32_t RESERVED0[256];
        uint32_t FSUB_0;
        uint32_t FSUB_1;
};

#define WUC ((volatile struct wuc_regs *) 0x40424000)

/* wwdt_regs.h
 * MSPM0 WWDT device registers
 */

struct wwdt_regs {
        volatile uint32_t RESERVED0[512];
        volatile uint32_t PWREN;
        volatile uint32_t RSTCTL;
        volatile uint32_t RESERVED1[3];
        volatile uint32_t RSTSTAT;
        volatile uint32_t RESERVED2[512];
        volatile uint32_t PDBGCTL;
        volatile uint32_t RESERVED3;
        struct event_regs CPU_INT;
        volatile uint32_t RESERVED4[36];
        volatile uint32_t EVT_MODE;
        volatile uint32_t RESERVED5[6];
        volatile uint32_t DESC;
        volatile uint32_t WWDTCTL0;
        volatile uint32_t WWDTCTL1;
        volatile uint32_t WWDTCNTRST;
        volatile uint32_t WWDTSTAT;
};

#define WWDT0 ((volatile struct wwdt_regs *) 0x40080000)
#define WWDT1 ((volatile struct wwdt_regs *) 0x40082000)
