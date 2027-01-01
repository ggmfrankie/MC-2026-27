#include "mspm0/core.h"
#include "mspm0/mspm0g.h"
#include <assert.h>
#include <stdio.h>

#define bit(num) (1 << (num))

const int GPIO_enable = 0x26000001;

typedef enum {
        IOMod_gpio = 1,
        IOMod_enablePeripheral = (1 << 7),
        IOMod_enableInput = (1 << 18),
        IOMod_enablePullUp = (1 << 17),
        IOMod_enablePullDown = (1 << 16),
    } IOMod;

const struct {
        int GPIO;
        int ENABLE_PERIPHERAL;
        int ENABLE_INPUT;
        int ENABLE_PULL_UP;
        int ENABLE_PULL_DOWN;

        int BUTTON_DEFAULT;
} IOMods = {
        IOMod_gpio,
        IOMod_enablePeripheral,
        IOMod_enableInput,
        IOMod_enablePullUp,
        IOMod_enablePullDown,
        IOMod_gpio | IOMod_enablePeripheral | IOMod_enableInput | IOMod_enablePullUp
};

typedef enum {
        Systick_enable = bit(0),
        Systick_clockSourceProcessor = bit(2),
        Systick_enableInterrupt = bit(1),
        Systick_countFlag = bit(16)
} SystickInit;

typedef struct {
        int index;
        int mask;
        int offset;
} Connection;

typedef struct {
        Connection connection;
        uint8_t value;
} Led;

#define newConnection(value, offset) (Connection){value, bit(offset), offset}

const Connection LED_R = newConnection(PINCM_PB4, 4);
const Connection LED_G = newConnection(PINCM_PB20, 20);
const Connection LED_B = newConnection(PINCM_PB13, 13);

const Connection ENCODER_A = newConnection(PINCM_PA26, 26);
const Connection ENCODER_B = newConnection(PINCM_PA25, 25);

const Connection ENCODER_BUTTON = newConnection(PINCM_PA24, 24);

Led Leds[] = {
        (Led){LED_R},
        (Led){LED_G},
        (Led){LED_B}
};

int getCurrentSystick() {
        return SYSTICK->VAL & (0x00ffffff);
}

void setSystickPeriodUs(int us) {
        float frequ = 32000000.f;

        SYSTICK->LOAD = (int)((float)us * 1e-6f * frequ);
}

void GPIO_init() {
        GPIOA->PWREN = GPIO_enable;
        GPIOB->PWREN = GPIO_enable;

        SYSTICK->CTRL = Systick_enable | Systick_enableInterrupt | Systick_clockSourceProcessor;
        setSystickPeriodUs(100);

        IOMUX->PINCM[LED_R.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;
        IOMUX->PINCM[LED_G.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;
        IOMUX->PINCM[LED_B.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;

        IOMUX->PINCM[ENCODER_A.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL | IOMods.ENABLE_INPUT;
        IOMUX->PINCM[ENCODER_B.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL | IOMods.ENABLE_INPUT;
        IOMUX->PINCM[ENCODER_BUTTON.index] = IOMods.BUTTON_DEFAULT;


        GPIOB->DOE |= LED_R.mask | LED_G.mask | LED_B.mask;

        //GPIOA->CPU_INT.ICLR = ENCODER_A.mask;
        GPIOA->CPU_INT.IMASK = ENCODER_A.mask | ENCODER_BUTTON.mask;

        NVIC->ISER = bit(1);
        //NVIC->ICPR = 1;

        GPIOA->POLARITY31_16 = (2 << ((ENCODER_A.offset - 16)*2)) | (2 << ((ENCODER_BUTTON.offset - 16)*2));
}

int main()
{
        GPIO_init();

        do {
                asm("wfi");
                         
        } while (1);
        return 0;
}

static struct {
        uint32_t tickCount;
        const uint32_t DEBOUNCE_TIME;
} timer = {.tickCount = 0, .DEBOUNCE_TIME = 50};

static struct {
        uint32_t tickCountLast;
        uint8_t index;
} encoder = { 0 };

static struct {
        uint32_t tickCountLast;
        uint32_t heldTickCount;
} button = {
        0
};

void irq_handler_systick()
{
        timer.tickCount++;
        uint32_t currTick = timer.tickCount % 256;

        if (currTick == 0) GPIOB->DOUT |= Leds[encoder.index].connection.mask;
        if (currTick == Leds[encoder.index].value) GPIOB->DOUT &= ~Leds[encoder.index].connection.mask;
}

#define clamp(x, lo, hi) (x < lo ? lo : (x > hi ? hi : x));

void irq_handler_group1()
{
        if (CPUSS->INTGRP[1].IIDX != 1) return;

        if (GPIOA->CPU_INT.MIS & ENCODER_A.mask) {
                if (timer.tickCount < encoder.tickCountLast + timer.DEBOUNCE_TIME) return;

                uint32_t direction = ~GPIOA->DIN & ENCODER_B.mask;
                
                int32_t oldColor = Leds[encoder.index].value;
                int32_t newColor = oldColor + (direction ? -1 : +1);

                // Branchless
                //newColor = oldColor + (-1 + !!direction * 2);

                uint8_t clamped = clamp(newColor, 0, 255);
                
                Leds[encoder.index].value = clamped;

                GPIOA->CPU_INT.ICLR = ENCODER_A.mask;
                encoder.tickCountLast = timer.tickCount;
        }

        if (GPIOA->CPU_INT.MIS & ENCODER_BUTTON.mask) {
                if (timer.tickCount < button.tickCountLast + timer.DEBOUNCE_TIME) return;
                button.tickCountLast = timer.tickCount;

                //☠️
                while (~GPIOA->DIN & ENCODER_BUTTON.mask) 
                        button.heldTickCount = timer.tickCount;

                if (button.heldTickCount - button.tickCountLast > 1000000000000) {
                        Leds[0].value = 0;
                        Leds[1].value = 0;
                        Leds[2].value = 0;
                } else {
                        ++encoder.index;
                        encoder.index %= 3;
                }
                GPIOA->CPU_INT.ICLR = ENCODER_BUTTON.mask;
                
        }
}
