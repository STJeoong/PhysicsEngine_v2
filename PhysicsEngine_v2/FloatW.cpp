#include "pch.h"
#include "FloatW.h"

FloatW& FloatW::operator=(const FloatW& other) { p = other.p; return *this; }
FloatW FloatW::operator+(const FloatW& other) const { return add_ps(p, other.p); }
FloatW& FloatW::operator+=(const FloatW& other) { p = add_ps(p, other.p); return *this; }
FloatW FloatW::operator-(const FloatW& other) const { return sub_ps(p, other.p); }
FloatW& FloatW::operator-=(const FloatW& other) { p = sub_ps(p, other.p); return *this; }
FloatW FloatW::operator*(const FloatW& other) const { return mul_ps(p, other.p); }
FloatW& FloatW::operator*=(const FloatW& other) { p = mul_ps(p, other.p); return *this; }
FloatW FloatW::operator/(const FloatW& other) const { return div_ps(p, other.p); }
FloatW& FloatW::operator/=(const FloatW& other) { p = div_ps(p, other.p); return *this; }