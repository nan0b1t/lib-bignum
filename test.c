#include "libbignum.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    for (size_t i = 0; i < 999; i++) {
        for (size_t j = 0; j < 999; j++) {
            bignum first = bignum_alloc_from_val(i);
            bignum second = bignum_alloc_from_val(j);
            bignum third = bignum_create_empty();
            bignum_add(&first, &second, &third);
            if (bignum_real_value_can_overflow(&third) != i + j) {
                printf("Failed on %ld + %ld\n", i, j);
                bignum_print_internals(&third);
                exit(1);
            }
            if (bignum_eq(&first, &second) != (i == j)) {
                printf("Failed on %ld == %ld\n", i, j);
                bignum_print_internals(&third);
                exit(1);
            }

            bignum_free(first);
            bignum_free(second);
            bignum_free(third);
        }
    }
}
