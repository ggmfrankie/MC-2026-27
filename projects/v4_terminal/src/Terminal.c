//
// Created by Stefan on 28.12.2026.
//

#include "Terminal.h"

#include <string.h>

void Terminal_run() {
    char buf[64];

    CStrView tokens[16];
    while (true) {
        size_t len = Uart_readLine(sizeof buf, buf);

        CStrView line = {.data = buf, .size = len};

        size_t it = CStrView_findFirst(line, ' ');

        CStrView commandToken = CStrView_substr(line, 0, it);

        CStrView_removePrefix(&line, commandToken.size);
    }
}
