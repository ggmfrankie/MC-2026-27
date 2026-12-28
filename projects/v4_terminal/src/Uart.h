//
// Created by Stefan on 28.12.2026.
//

#pragma once
#include <stddef.h>

void Uart_init();

void Uart_putChar(char c);

char Uart_getChar();

void Uart_putString(const char* s);

int Uart_readLine(size_t len, char buf[static len]);