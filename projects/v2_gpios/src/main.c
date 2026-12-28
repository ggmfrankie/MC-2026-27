
#include <ctype.h>

#include "mspm0/mspm0g.h"
#include <stddef.h>
#include <string.h>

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
} IOMods = {
    IOMod_gpio,
    IOMod_enablePeripheral,
    IOMod_enableInput,
    IOMod_enablePullUp,
    IOMod_enablePullDown,
};

typedef struct {
    int index;
    int mask;
    int offset;
} Connection;

#define newConnection(value, offset) (Connection){value, bit(offset), offset}

[[maybe_unused]]
Connection newConnectionImpl(const char* name, int value){
    int total = 0;
    int pow = 1;

    for(size_t i = strlen(name); i --> 0;) {
        char digit = name[i];
        if(!isdigit(digit)) break;

        total += (digit - '0') * pow;
        pow *= 10;
    }

    return (Connection){
        value,
        bit(total),
        total
    };
}

const Connection LED_R = newConnection(PINCM_PB4, 4);
const Connection LED_G = newConnection(PINCM_PB20, 20);
const Connection LED_B = newConnection(PINCM_PB13, 13);

const Connection BUTTON_LEFT = newConnection(PINCM_PB1, 1);
const Connection BUTTON_Right = newConnection(PINCM_PB12, 12);
const Connection BUTTON_MIDDLE = newConnection(PINCM_PB24, 24);

int getPressed() {
    int mask = (BUTTON_LEFT.mask | BUTTON_Right.mask | BUTTON_MIDDLE.mask);

    /**
     * 011011
     * 001010
     * 110101
     * 000100
     */
    return (~(GPIOB->DIN)) & mask;
}

int getToggled() {
    static int oldState = 0; // 0011
    int currentState = getPressed(); // 1001

    int changed = (currentState ^ oldState) & currentState;

    oldState = currentState;

    return changed;
}

void delay(int amount){
    while (amount--) asm volatile ("nop");
}

void test() {
    while (1) {
        int button = !!(GPIOB->DIN & BUTTON_LEFT.mask);
        
        GPIOB->DOUT = (button << LED_R.offset);

        for (int i = 0; i < 1000000; ++i) asm volatile ("nop");
    }
}

void GPIO_init() {
    GPIOA->PWREN = GPIO_enable;
    GPIOB->PWREN = GPIO_enable;

    IOMUX->PINCM[LED_R.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;
    IOMUX->PINCM[LED_G.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;
    IOMUX->PINCM[LED_B.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL;

    IOMUX->PINCM[BUTTON_LEFT.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL | IOMods.ENABLE_INPUT | IOMods.ENABLE_PULL_UP;
    IOMUX->PINCM[BUTTON_Right.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL | IOMods.ENABLE_INPUT | IOMods.ENABLE_PULL_UP;
    IOMUX->PINCM[BUTTON_MIDDLE.index] = IOMods.GPIO | IOMods.ENABLE_PERIPHERAL | IOMods.ENABLE_INPUT | IOMods.ENABLE_PULL_UP;

    GPIOB->DOE |= LED_R.mask | LED_G.mask | LED_B.mask;
}

#define clamp(x, lo, hi) (x < lo ? lo : (x > hi ? hi : x));

int main() {
    typedef enum {
        AUTO = 0,
        MANUAL = 1
    } State;

    int cycles[] = {
        LED_B.mask,
        LED_R.mask | LED_B.mask,
        LED_R.mask,
        LED_R.mask | LED_G.mask,
        LED_G.mask,
        LED_G.mask | LED_B.mask
    };
    int size = sizeof(cycles)/sizeof(cycles[0]);
    int counter = 0;

    GPIO_init();

    int state = AUTO;
    while (1) {
        GPIOB->DOUT = cycles[counter];

        int toggled = getToggled();
        switch (state) {
            case AUTO:
                delay(1243140);

                counter = (counter+1)%size;
                goto Poll;

            case MANUAL:
                delay(12431);
                int toggledButtons = toggled & ~BUTTON_MIDDLE.mask;

                if(toggledButtons) counter += (toggledButtons & BUTTON_LEFT.mask) ? -1 : 1; 
                //counter = clamp(counter, 0, size-1);
                if(counter < 0) counter = size-1;
                else if(counter >= size) counter = 0;

                goto Poll;

            Poll:
                if(toggled & BUTTON_MIDDLE.mask) state = !state;
        }
    }

    test();
    return 0;
}
