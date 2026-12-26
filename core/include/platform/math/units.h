#pragma once

#ifndef UNITS_H
#define UNITS_H

#if defined(NADIA_MATH_FIXEDPOINT)
#  include <platform/math/backends/fixedpoint.h>
#else
#  include <platform/math/backends/floatingpoint.h>
#endif

// Struct constructor.
// In Nadia, the float and double declaration must follow the next form:
// nadia_float_t n = nadia_f(1.0);
nadia_float_t nadia_f(double n);

#endif // End of UNITS_H
