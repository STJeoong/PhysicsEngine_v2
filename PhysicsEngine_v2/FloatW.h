#pragma once
#include "SIMD.h"
union FloatW
{
	FloatW(ps p) : p(p) {}
	FloatW() : p(setzero_ps()) {}
	FloatW(float f) : p(set1_ps(f)) {}
#if defined(AVX)
	FloatW(float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
		: p(setr_ps(f1, f2, f3, f4, f5, f6, f7, f8)) {}
#elif defined(SSE)
	FloatW(float f1, float f2, float f3, float f4) : p(setr_ps(f1, f2, f3, f4)) {}
#endif
	FloatW& operator=(const FloatW& other);
	FloatW operator+(const FloatW& other) const;
	FloatW& operator+=(const FloatW& other);
	FloatW operator-(const FloatW& other) const;
	FloatW& operator-=(const FloatW& other);
	FloatW operator*(const FloatW& other) const;
	FloatW& operator*=(const FloatW& other);
	FloatW operator/(const FloatW& other) const;
	FloatW& operator/=(const FloatW& other);

	ps p;
	float v[WIDE_WIDTH];
};