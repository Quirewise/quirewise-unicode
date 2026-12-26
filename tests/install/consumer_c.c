#include "quirewise/unicode/unicode.h"

#include <stdio.h>

int main(void) {
    const uint32_t word[] = {0x0644u, 0x0627u};
    if (qwu_bidi_class(0x05D0u) != QWU_BIDI_R ||
        !qwu_is_arabic_ligature_sequence(word, 2u)) {
        return 1;
    }
    printf("consumer-c: ok unicode %s\n", qwu_version_string());
    return 0;
}
