//
// Created by Stefan on 28.12.2026.
//

#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char* data;
    size_t size;
} CStrView;

size_t CStrView_findFirst(CStrView sv, char c);

CStrView CStrView_substr(CStrView sv, size_t start, size_t len);

void CStrView_removePrefix(CStrView* sv, size_t len);