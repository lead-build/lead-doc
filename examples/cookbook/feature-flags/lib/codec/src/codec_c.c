#include <stdio.h>

#include "codec.h"

void codec_c_run(void) {
    printf("feat_c: checksum %u\n", codec_checksum("c"));
}
