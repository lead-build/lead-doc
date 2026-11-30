#include <stdio.h>

#include "codec.h"

void codec_b_run(void) {
    printf("feat_b: checksum %u\n", codec_checksum("b"));
}
