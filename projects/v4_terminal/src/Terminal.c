//
// Created by Stefan on 28.12.2026.
//

#include "Terminal.h"

#include <string.h>

#include "CStrView.h"
#include "Uart.h"

#define carrSize(pArray) (sizeof(pArray)/sizeof(*pArray))

static void help(size_t n, CStrView tokens[n]) {

}

static void rgbset(size_t n, CStrView tokens[n]) {

}

static void rgbclear(size_t n, CStrView tokens[n]) {

}

static void ledset(size_t n, CStrView tokens[n]) {

}

static void lightbar(size_t n, CStrView tokens[n]) {

}

typedef struct {
    CStrView command;
    void (*func)(size_t n, CStrView tokens[n]);
} Command;

static Command commandTable[] = {
    {CStrView_fromLiteral("help"), help},
    {CStrView_fromLiteral("rgbset"), rgbset},
    {CStrView_fromLiteral("rgbclear"), rgbclear},
    {CStrView_fromLiteral("ledset"), ledset},
    {CStrView_fromLiteral("lightbar"), lightbar}
};

static void Terminal_processCommand(const size_t n, CStrView tokens[n]) {
    const CStrView commandName = tokens[0];
    for (size_t i = 0; i < carrSize(commandTable); ++i) {
        const Command* curr = &commandTable[i];

        if (CStrView_equals(curr->command, commandName)) {
            curr->func(n-1, tokens+1);
        }
    }
}

void Terminal_run() {
    char buf[64];

    CStrView tokens[16];
    while (true) {
        Uart_putString("Hello uwu\r\n");
        continue;
        const size_t len = Uart_readLine(carrSize(buf), buf);

        const CStrView line = {.data = buf, .size = len};

        const size_t tokenCount = CStrView_splitChar(line, ' ', carrSize(tokens), tokens);

        Terminal_processCommand(tokenCount, tokens);
    }
}
