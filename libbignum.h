#ifndef LIB_BIGNUM
#define LIB_BIGNUM

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *_start;
    uint64_t length;
    uint64_t _capacity;
    int sign; // negative means negative. positive means positive. zero means zero
} bignum;

bignum bignum_alloc_zero(int capacity);
bignum bignum_create_empty();
bignum bignum_alloc_from_val(int64_t val);
bool bignum_eq(const bignum *a, const bignum *b);
void bignum_copy(const bignum *src, bignum *dest);
void bignum_zero_digits(bignum *num);
void bignum_free(bignum num);
void bignum_add(const bignum *a, const bignum *b, bignum *result);
void bignum_sub(const bignum *a, const bignum *b, bignum *result);
void bignum_print_internals(const bignum *num);
intmax_t bignum_real_value_can_overflow(const bignum *num);

#endif
