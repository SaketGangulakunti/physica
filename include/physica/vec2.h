#pragma once
#include <cmath>
#include <algorithm>
#include <ostream>

namespace physica {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;
    constexpr Vec2(float x_, float y_) : x(x_), y(y_) {}

    constexpr Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    constexpr Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }
    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }
    constexpr Vec2 operator-() const { return {-x, -y}; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s) { x *= s; y *= s; return *this; }
    Vec2& operator/=(float s) { x /= s; y /= s; return *this; }

    constexpr float length_sq() const { return x * x + y * y; }
    float length() const { return std::sqrt(length_sq()); }
    Vec2 normalized() const {
        float len = length();
        if (len < 1e-12f) return {0.0f, 0.0f};
        return {x / len, y / len};
    }
    constexpr float dot(const Vec2& o) const { return x * o.x + y * o.y; }
    constexpr float cross(const Vec2& o) const { return x * o.y - y * o.x; }
    constexpr Vec2 perpendicular() const { return {-y, x}; }
    constexpr Vec2 rotated(float cos_a, float sin_a) const {
        return {x * cos_a - y * sin_a, x * sin_a + y * cos_a};
    }
};

inline constexpr Vec2 operator*(float s, const Vec2& v) { return v * s; }

} // namespace physica
