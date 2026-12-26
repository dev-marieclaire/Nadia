#include <platform/math/mathlib.h>

nadia_float_t addf(nadia_float_t a, nadia_float_t b)
{ return (nadia_float_t) { ._repr = a._repr + b._repr }; }

nadia_float_t subf(nadia_float_t a, nadia_float_t b)
{ return (nadia_float_t) { ._repr = a._repr - b._repr }; }

nadia_float_t mulf(nadia_float_t a, nadia_float_t b)
{ return (nadia_float_t) { ._repr = a._repr * b._repr }; }

nadia_float_t divf(nadia_float_t a, nadia_float_t b)
{ return (nadia_float_t) { ._repr = a._repr / b._repr }; }

bool is_equal(nadia_float_t a, nadia_float_t b)
{ return a._repr == b._repr; }

bool is_greater(nadia_float_t a, nadia_float_t b)
{ return a._repr > b._repr; }

bool is_less(nadia_float_t a, nadia_float_t b)
{ return a._repr < b._repr; }

bool is_greater_or_equal(nadia_float_t a, nadia_float_t b)
{ return a._repr >= b._repr; }

bool is_less_or_equal(nadia_float_t a, nadia_float_t b)
{ return a._repr <= b._repr; }

nadia_float_t nadia_floor(nadia_float_t n)
{
    float x = n._repr;
    if (isnan(x) || isinf(x)) return n;   // Floor(NaN)=NaN, floor(±inf)=±inf
    float t = (float)(long long) x;       // Truncates towards zero
    if (t > x) t -= 1.0f;                 // Adjusts for negatives
    return (nadia_float_t){ ._repr = t };
}

// Calling nadia_floor and casting its result back to int32_t was wasteful.
int32_t nadia_floor_to_int(nadia_float_t n)
{
    int64_t t = (int64_t) n._repr;
    if ((float) t > n._repr) t -= 1;
    return (int32_t) t;
}

nadia_float_t nadia_ceil(nadia_float_t n)
{
    float x = n._repr;
    if (isnan(x) || isinf(x)) return n;
    float t = (float)(long long) x;
    if (t < x) t += 1.0f; // It's the same logic as floor, the only change is this condition, and it adds instead of subtracting.
    return (nadia_float_t) { ._repr = t };
}

int32_t nadia_ceil_to_int(nadia_float_t n)
{
    int64_t t = (int64_t) n._repr;
    if ((float) t < n._repr) t += 1;
    return (int32_t) t;
}

nadia_float_t nadia_round(nadia_float_t n)
{
    float x = n._repr;
    if (isnan(x) || isinf(x)) return n;
    if (x == 0.0f) return n;
    if (x >= 8388608.0f || x <= -8388608.0f) return n;

    float t    = (float)(int64_t) x;
    float frac = x - t; // Gets the fractional side.
    if      (frac >=  0.5f) t += 1.0f;
    else if (frac <= -0.5f) t -= 1.0f;
    return (nadia_float_t) { ._repr = t };
}

int32_t nadia_round_to_int(nadia_float_t n)
{
    int64_t t    = (int64_t) n._repr;
    float   frac = n._repr - (float) t;
    if      (frac >=  0.5f) t += 1;
    else if (frac <= -0.5f) t -= 1;
    return (int32_t)t;
}

nadia_float_t float_from_int(int32_t n)
{ return (nadia_float_t) { ._repr = (float) n}; }
