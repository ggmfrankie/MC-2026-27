//
// Created by Stefan on 28.12.2026.
//

#pragma once

#define bit(num) (1 << (num))
#include <stdint.h>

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
typedef enum {
    Polarity_fallingEdge = 0x2U,
} Polarity;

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

void enableGPIO();
void enableSystick(int intervalUs);
void enableAsButton(const Connection* connection);
void enableAsOutput(const Connection* connection);