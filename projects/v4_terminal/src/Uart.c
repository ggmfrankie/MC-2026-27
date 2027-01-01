//
// Created by Stefan on 28.12.2026.
//

#include "Uart.h"

#include <assert.h>
#include <string.h>

#include "Utils.h"
#include "mspm0/mspm0g.h"

// From datasheet UART Flag status and Reg sheet

struct {
    const struct {
        uint32_t BUSY;
        uint32_t IN_QUEUE_EMPTY;
        uint32_t IN_QUEUE_FULL;
        uint32_t OUT_QUEUE_EMPTY;
        uint32_t OUT_QUEUE_FULL;
    } status;

    char* const outData;
    char* const inData;
} UART = {
    .status = {
        .BUSY = bit(0),
        .IN_QUEUE_EMPTY = bit(2),
        .IN_QUEUE_FULL = bit(3),
        .OUT_QUEUE_EMPTY = bit(6),
        .OUT_QUEUE_FULL = bit(7)
    },
    .outData = (char* const) &UART0->RXDATA,
    .inData  = (char* const) &UART0->TXDATA
};

constexpr Connection tX = newConnection(PINCM_PA10, 10);
constexpr Connection rX = newConnection(PINCM_PA11, 11);

void Uart_init() {
    IOMUX->PINCM[tX.index] = IOMod_enablePeripheral | 2;
    IOMUX->PINCM[rX.index] = IOMod_enablePeripheral | 2 | IOMod_enableInput;

    // Sorry hab des aus ner Lösung der Mechatroniker gestohlen. K. A. was das macht
    UART0->RSTCTL = (0xB1<<24)|(1<<0);      //Reset UART
    UART0->PWREN = 0x26000001;
    UART0->CTL0 &= ~(1<<0);     //UART aus
    UART0->CLKSEL = (1<<3);     //32MHz
    UART0->IBRD = 208;          //BR 9600
    UART0->FBRD = 21;
    UART0->CTL0 |= (1<<17);     //FIFOs von 1bit auf 4bit erweitert ->bessere Pufferung
    UART0->LCRH = (3<<4);       //Setze 8N1 (8bit Wort, Parity none, Stopbit 1)
    UART0->CTL0 |= 1;           //UART ein
}

void Uart_putChar(char c) {
    // Wait for space in queue
    while (UART0->STATUS & UART.status.OUT_QUEUE_FULL) asm ("nop");
    *UART.outData = c;
}

char Uart_getChar() {
    // Wait for something to be received
    while (UART0->STATUS & UART.status.IN_QUEUE_EMPTY) asm("nop");

    return *UART.inData;
}

void Uart_putString(const char* s) {
    for (; *s != '\0'; ++s) Uart_putChar(*s);

    // Wait for queue to empty
    while (!(UART0->STATUS & UART.status.OUT_QUEUE_EMPTY)) asm("nop");
}

int Uart_readLine(const size_t len, char buf[static len]) {
    if (len == 0) return 0;

    size_t i = 0;
    for (char c; c = Uart_getChar(), i < len; ++i) {
        if (c == '\r') break;
        buf[i] = c;
    }

    // Check if size is sufficient
    assert(i+2 < len);

    constexpr char terminator[] = "\r\n";
    // Terminate the string with "\r\n"
    memcpy(buf + i, terminator, sizeof(terminator));
    // echo
    Uart_putString(buf);

    // remove "\r\n" and null terminate
    buf[i] = '\0';

    return i;
}
