#include <stdio.h>

#include "codec.h"
#include "feat_a.h"

int main(void) {
    puts("my_app");
#if HAS_FEAT_A
    feat_a_run();
#endif
#if HAS_FEAT_B
    codec_b_run();
#endif
#if HAS_FEAT_C
    codec_c_run();
#endif
#if HAS_FEAT_A && HAS_FEAT_B
    feat_a_b_run();
#endif
    return 0;
}
