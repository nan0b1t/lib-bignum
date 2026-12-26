#include "libbignum.h"
#include <stdio.h>

int main(void) {
    bignum ba = bignum_alloc_zero(5);
    bignum bb = bignum_alloc_from_val(234234449);
    bignum bc = bignum_alloc_from_val(42);
    bignum bd = bignum_alloc_from_val(0);
    bignum be = bignum_create_empty();

    bignum_print_internals(&ba);
    bignum_print_internals(&bb);
    bignum_print_internals(&bc);
    bignum_print_internals(&bd);

    printf("Adding...\n");
    bignum_add(&bb, &bc, &be);
    printf("Result: \n");
    bignum_print_internals(&be);

    bignum_free(ba);
    bignum_free(bb);
    bignum_free(bc);
    bignum_free(bd);
    bignum_free(be);
}
