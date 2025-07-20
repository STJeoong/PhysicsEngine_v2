#include "pch.h"
#include "Vec2W.h"

FloatW Vec2W::dot(const Vec2W& v1, const Vec2W& v2) { return fmadd_ps(v1.x.p, v2.x.p, (v1.y * v2.y).p); }
FloatW Vec2W::cross(const Vec2W& v1, const Vec2W& v2) { return fmsub_ps(v1.x.p, v2.y.p, (v1.y * v2.x).p); }
Vec2W Vec2W::cross(const Vec2W& v, const FloatW& z) { return { v.y * z, v.x * z * -1.0f }; }
Vec2W Vec2W::cross(const FloatW& z, const Vec2W& v) { return { v.y * z * -1.0f, v.x * z }; }


Vec2W Vec2W::operator+(const Vec2W& other) const { return { x + other.x, y + other.y }; }
Vec2W& Vec2W::operator+=(const Vec2W& other) { x += other.x; y += other.y; return *this; }
Vec2W Vec2W::operator-(const Vec2W& other) const { return { x - other.x, y - other.y }; }
Vec2W& Vec2W::operator-=(const Vec2W& other) { x -= other.x; y -= other.y; return *this; }
Vec2W Vec2W::operator*(FloatW f) const { return { x * f, y * f }; }
Vec2W& Vec2W::operator*=(FloatW f) { x *= f; y *= f; return *this; }
Vec2W Vec2W::operator/(FloatW f) const { return { x / f, y / f }; }
Vec2W& Vec2W::operator/=(FloatW f) { x /= f; y /= f; return *this; }
Vec2W operator*(FloatW f, const Vec2W& v) { return v * f; }