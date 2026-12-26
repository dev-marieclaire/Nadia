#pragma once

#ifndef MATHLIB_H
#define MATHLIB_H

#include <platform/math/units.h>

// Aritmethic.
nadia_float_t addf(nadia_float_t a, nadia_float_t b);
nadia_float_t subf(nadia_float_t a, nadia_float_t b);
nadia_float_t mulf(nadia_float_t a, nadia_float_t b);
nadia_float_t divf(nadia_float_t a, nadia_float_t b);

// Comparisons.
bool is_equal(nadia_float_t a, nadia_float_t b);
bool is_greater(nadia_float_t a, nadia_float_t b);
bool is_less(nadia_float_t a, nadia_float_t b);
bool is_greater_or_equal(nadia_float_t a, nadia_float_t b);
bool is_less_or_equal(nadia_float_t a, nadia_float_t b);

// Floor, ceiling and rounding.
nadia_float_t nadia_floor(nadia_float_t n);
int32_t nadia_floor_to_int(nadia_float_t n);

nadia_float_t nadia_ceil(nadia_float_t n);
int32_t nadia_ceil_to_int(nadia_float_t n);

nadia_float_t nadia_round(nadia_float_t n);
int32_t nadia_round_to_int(nadia_float_t n);

// Parsing.
nadia_float_t float_from_int(int n);

#endif // End of MATHLIB_H
