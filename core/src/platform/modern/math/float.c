// platform/modern/math/units.h
#include <platform/math/units.h>

nadia_float_t nadia_f(double n)
{ return (nadia_float_t){ ._repr = (float) n }; }
