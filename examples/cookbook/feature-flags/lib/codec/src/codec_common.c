#include "codec.h"

unsigned codec_checksum(const char *data) {
    unsigned sum = 0;
    while (*data) {
        sum += (unsigned char)*data++;
    }
    return sum;
}
