#include <stdio.h>

#include "codec.h"
#include "feat_a.h"

void feat_a_b_run(void) {
    printf("feat_a + feat_b: checksum %u\n", codec_checksum("ab"));
}
