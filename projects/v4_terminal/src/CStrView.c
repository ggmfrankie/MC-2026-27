//
// Created by Stefan on 28.12.2026.
//

#include "CStrView.h"

#include <assert.h>

size_t CStrView_findFirst(const CStrView sv, const char c) {
    size_t i = 0;

    for (; i + 3 < sv.size; i += 4) {
        if (sv.data[i] == c)   return i;
        if (sv.data[i+1] == c) return i+1;
        if (sv.data[i+2] == c) return i+2;
        if (sv.data[i+3] == c) return i+3;
    }

    for (; i < sv.size; i++) {
        if (sv.data[i] == c) return i;
    }

    return SIZE_MAX;
}

CStrView CStrView_substr(CStrView sv, size_t start, size_t len) {
    assert(start <= len && len <= sv.size);

    return (CStrView) {sv.data + start, len};
}

void CStrView_removePrefix(CStrView* sv, size_t len) {
    assert(len <= sv->size);

    sv->data += len;
    sv->size -= len;
}
