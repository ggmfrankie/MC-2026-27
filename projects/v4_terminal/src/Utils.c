//
// Created by Stefan on 28.12.2026.
//

#include "Utils.h"

#include "mspm0/core.h"
#include "mspm0/mspm0g.h"
void enableGPIO() {
    GPIOA->PWREN = GPIO_enable;
    GPIOB->PWREN = GPIO_enable;
}

static void setSystickPeriodUs(const int us) {
    constexpr float frequency = 32000000.f;

    SYSTICK->LOAD = (int)((float)us * 1e-6f * frequency);
}

void enableSystick(const int intervalUs) {
    SYSTICK->CTRL = Systick_enable | Systick_enableInterrupt | Systick_clockSourceProcessor;
    setSystickPeriodUs(intervalUs);
}

void enableAsButton(const Connection* connection) {
    IOMUX->PINCM[connection->index] |= IOMod_gpio | IOMod_enablePeripheral | IOMod_enableInput | IOMod_enablePullUp;

    GPIOA->CPU_INT.IMASK |= connection->mask;

    if (connection->offset >= 16) {
        GPIOA->POLARITY31_16 |= (Polarity_fallingEdge << ((connection->offset - 16)*2));
    } else {
        GPIOA->POLARITY15_0  |= (Polarity_fallingEdge << ((connection->offset)*2));
    }
}

void enableAsOutput(const Connection* connection) {
    IOMUX->PINCM[connection->index] = IOMod_gpio | IOMod_enablePeripheral;
    GPIOB->DOE |= connection->mask;
}
