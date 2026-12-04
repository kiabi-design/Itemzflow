// Workaround for toolchain math.h signbit conflict
// The toolchain math.h declares signbit for float/double/long double 
// but causes "conflicting declaration" errors in C++ mode
#ifndef __MATH_FIX_H__
#define __MATH_FIX_H__

// Forward declare signbit to prevent toolchain math.h from declaring conflicting versions
#ifdef __cplusplus
extern "C++" {
    // These will be provided by <cmath> when included later
    inline int signbit(float) = delete;
    inline int signbit(double) = delete;
    inline int signbit(long double) = delete;
}
#endif

// Prevent toolchain math.h from declaring its own signbit
#define _SIGNBIT_DECLARED 1
#define __signbit_defined 1

#endif // __MATH_FIX_H__
