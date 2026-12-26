#include "libbignum.h"
#include <stdbool.h>
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static void *xcalloc(size_t nmemb, size_t size) {
    void *ptr = calloc(nmemb, size);
    if (!ptr && nmemb != 0 && size != 0) {
        perror("lib_bignum: xcalloc");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

static int num_digits(int64_t val) {
    if (val == 0) {
        return 1;
    }

    val = labs(val);
    int places = 0;
    while (val) {
        val /= 10;
        places++;
    }

    return places;
}

static void set_place_values(uint8_t *start, int64_t val) {  // assumes there is enough space to hold the value
    val = labs(val);
    if (val == 0) {
        return;
    }

    while (val) {
        *start = val % 10;
        start++;
        val /= 10;
    }
}

bignum bignum_create_empty() {
    return (bignum) {._capacity = 0, ._start = NULL, .length = 0, .sign = 0};
}

bignum bignum_alloc_zero(int capacity) {
    bignum result;
    result._capacity = capacity;
    result.length = 0;
    result.sign = 0;
    result._start = xcalloc(capacity, sizeof(uint8_t));

    return result;
}

bignum bignum_alloc_from_val(int64_t val) {
    int nd = num_digits(val);

    bignum result = bignum_alloc_zero(nd);

    if (val < 0) {
        result.sign = -1;
    } else if (val > 0) {
        result.sign = 1;
    } else {
        result.sign = 0;
    }

    result.length = nd;

    set_place_values(result._start, val);

    return result;
}

void bignum_zero_digits(bignum *num) {
    memset(num, 0, num->length);
}

void bignum_free(bignum num) {
    if (num._start != NULL) {
        free(num._start);
    }
}

void bignum_print_internals(const bignum *num) {
    printf("Printing bignum at %p\n", num);
    printf("  Num->capacity: %ld\n", num->_capacity);
    printf("  Num->sign: %d\n", num->sign);
    printf("  Num->length: %ld digits\n", num->length);
    printf("  Printing digits starting at %p (least value first):\n", num->_start);

    for (size_t i = 0; i < num->length; i++) {
        printf("    %d\n", num->_start[i]);
    }
}

static inline long max_u64(uint64_t a, uint64_t b) {
    return (a > b) ? a : b;
}

void bignum_copy(const bignum *src, bignum *dest) {
    *dest = *src;
    dest->_start = xcalloc(src->_capacity, 1);
    memcpy(dest->_start, src->_start, src->length);
}

void bignum_add(const bignum *a, const bignum *b, bignum *result) {
    if (b->sign == 0) {
        bignum_copy(a, result);
        return;
    }
    if (a->sign == 0) {
        bignum_copy(b, result);
        return;
    }

    if (a->sign != b->sign) {
        if (a->sign == 1) {
            bignum_sub(a, b, result);
            return;
        }
        if (b->sign == 1) {
            bignum_sub(b, a, result);
            return;
        }
    }

    uint64_t start_length = max_u64(a->length, b->length);
    if (result->length > start_length + 1) {
        bignum_zero_digits(result);
    } else {
        bignum_free(*result);
        *result = bignum_alloc_zero(start_length + 1);
        result->sign = a->sign;
    }

    int carry = 0;
    for (int i = 0; i < start_length; i++) {
        if (i >= a->length && carry == 0) {
            memcpy(&result->_start[i], &b->_start[i], b->length - i);
            result->length += b->length - i;
            break;
        }
        if (i >= b->length && carry == 0) {
            memcpy(&result->_start[i], &a->_start[i], a->length - i);
            result->length += a->length - i;
            break;
        }

        int as;
        if (i >= a->length) {
            as = 0;
        } else {
            as = a->_start[i];
        }
        int bs;
        if (i >= b->length) {
            bs = 0;
        } else {
            bs = b->_start[i];
        }

        int sum = bs + as + carry;
        carry = sum / 10;
        result->_start[i] = sum % 10;
        result->length++;

        if (carry > 0 && i == start_length - 1) {
            start_length++;
        }
    }
}

bool bignum_eq(const bignum *a, const bignum *b) {
    if (a->sign != b->sign) {
        return false;
    }
    if (a->sign == 0 && a->sign == 0) {
        return true;
    }
    if (a->length != b->length) {
        return false;
    }

    for (uint64_t i = 0; i < a->length; i++) {
        if (a->_start[i] != b->_start[i]) {
            return false;
        }
    }

    return true;
}

// TODO implement this
bool bignum_less_than(const bignum *a, const bignum *b) {
    if (a->sign == 0 && a->sign == 0) {
        return false;
    }

    if (a )

    if (a->length != b->length) {
        return false;
    }

    for (uint64_t i = 0; i < a->length; i++) {
        if (a->_start[i] != b->_start[i]) {
            return false;
        }
    }

    return true;
}

// TODO implement this
void bignum_sub(const bignum *a, const bignum *b, bignum *result) {
    if (b->sign == 0) {
        bignum_copy(a, result);
        return;
    } else if (a->sign == 0) {
        bignum_copy(b, result);
    }

    if (bignum_eq(a, b)) {
        free(result);
        *result = bignum_alloc_zero(0);
    }


}

intmax_t bignum_real_value_can_overflow(const bignum *num) {
    if (num->sign == 0) {
        return 0;
    }

    intmax_t factor = 1;
    intmax_t result = 0;

    for (int i = 0; i < num->length; i++) {
        result += num->_start[i] * factor;
        factor *= 10;
    }

    if (num->sign < 0) {
        return -result;
    }
    return result;
}
