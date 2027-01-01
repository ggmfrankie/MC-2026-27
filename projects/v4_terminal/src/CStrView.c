//
// Created by Stefan on 28.12.2026.
//

#include "CStrView.h"

#include <assert.h>
#include <string.h>

bool CStrView_equals(const CStrView a, const CStrView b) {
    if (a.size != b.size) return false;
    return memcmp(a.data, b.data, sizeof(*a.data) * a.size) == 0;
}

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

CStrView CStrView_substr(const CStrView sv, const size_t start, const size_t len) {
    assert(start <= len && len <= sv.size);

    return (CStrView) {sv.data + start, len};
}

void CStrView_removePrefix(CStrView* sv, const size_t len) {
    assert(len <= sv->size);

    sv->data += len;
    sv->size -= len;
}

size_t CStrView_splitChar(const CStrView sv, const char delim, const size_t n, CStrView buf[static n]) {
    size_t index = 0;
    for (const char *curr = sv.data, *start = curr, *const end = curr + sv.size; curr < end; curr++) {
        const size_t currLen = curr - start;
        const char c = *curr;

        if (c != delim || currLen == 0) continue;

        if (index >= n) return index;

        buf[index++] = (CStrView){.data = start, .size = currLen};
        start = curr + 1;
    }
    return index;
}


