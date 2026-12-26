#include "quirewise/unicode/unicode.h"

#include <cstdio>

int main() {
    const uint32_t *out = nullptr;
    uint32_t count = 0;
    if (!qwu_expand_latin_ligature(0xFB03u, &out, &count) || count != 3 ||
        out[0] != 'f' || out[2] != 'i') {
        return 1;
    }
    std::printf("consumer-cpp: ok unicode %s\n", qwu_version_string());
    return 0;
}
