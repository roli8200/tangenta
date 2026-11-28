// GLSL-artige Vektortypen und Funktionen für die C++- und die CUDA-Fassung des Raytracer-Kerns
// (RtKernel.inc). GLSL bringt das alles selbst mit. Nur, was der Kern braucht.

#ifndef VEK_RT_MATH_H
#define VEK_RT_MATH_H

#if defined(__CUDACC__)
#define RTD __device__ __forceinline__
#define RT_SQRT sqrtf
#define RT_POW powf
#define RT_EXP expf
#define RT_LOG logf
#define RT_EXP2 exp2f
#define RT_FLOOR floorf
#define RT_SIN sinf
#define RT_COS cosf
#define RT_ACOS acosf
#define RT_ATAN2 atan2f
#define RT_FABS fabsf
typedef unsigned int uint;
#else
#include <cmath>
#include <cstdint>
#define RTD inline
#define RT_SQRT std::sqrt
#define RT_POW std::pow
#define RT_EXP std::exp
#define RT_LOG std::log
#define RT_EXP2 std::exp2
#define RT_FLOOR std::floor
#define RT_SIN std::sin
#define RT_COS std::cos
#define RT_ACOS std::acos
#define RT_ATAN2 std::atan2
#define RT_FABS std::fabs
typedef std::uint32_t uint;
#endif

namespace rtk {

struct vec2 {
    float x, y;
    RTD vec2() : x(0.0f), y(0.0f) {}
    RTD explicit vec2(float v) : x(v), y(v) {}
    RTD vec2(float a, float b) : x(a), y(b) {}
};

struct vec3 {
    float x, y, z;
    RTD vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    RTD explicit vec3(float v) : x(v), y(v), z(v) {}
    RTD vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct vec4 {
    float x, y, z, w;
    RTD vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    RTD explicit vec4(float v) : x(v), y(v), z(v), w(v) {}
    RTD vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    RTD vec4(const vec3& v, float d) : x(v.x), y(v.y), z(v.z), w(d) {}
};

RTD vec2 operator+(vec2 a, vec2 b) { return vec2(a.x + b.x, a.y + b.y); }
RTD vec2 operator-(vec2 a, vec2 b) { return vec2(a.x - b.x, a.y - b.y); }
RTD vec2 operator*(vec2 a, float s) { return vec2(a.x * s, a.y * s); }
RTD vec2 operator*(float s, vec2 a) { return vec2(a.x * s, a.y * s); }

RTD vec3 operator+(vec3 a, vec3 b) { return vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
RTD vec3 operator-(vec3 a, vec3 b) { return vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
RTD vec3 operator*(vec3 a, vec3 b) { return vec3(a.x * b.x, a.y * b.y, a.z * b.z); }
RTD vec3 operator/(vec3 a, vec3 b) { return vec3(a.x / b.x, a.y / b.y, a.z / b.z); }
RTD vec3 operator*(vec3 a, float s) { return vec3(a.x * s, a.y * s, a.z * s); }
RTD vec3 operator*(float s, vec3 a) { return vec3(a.x * s, a.y * s, a.z * s); }
RTD vec3 operator/(vec3 a, float s) { return vec3(a.x / s, a.y / s, a.z / s); }
RTD vec3 operator+(vec3 a, float s) { return vec3(a.x + s, a.y + s, a.z + s); }
RTD vec3 operator-(vec3 a, float s) { return vec3(a.x - s, a.y - s, a.z - s); }
RTD vec3 operator-(vec3 a) { return vec3(-a.x, -a.y, -a.z); }
RTD vec3& operator+=(vec3& a, vec3 b) { a = a + b; return a; }
RTD vec3& operator-=(vec3& a, vec3 b) { a = a - b; return a; }
RTD vec3& operator*=(vec3& a, vec3 b) { a = a * b; return a; }
RTD vec3& operator*=(vec3& a, float s) { a = a * s; return a; }

RTD vec4 operator+(vec4 a, vec4 b) { return vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
RTD vec4& operator+=(vec4& a, vec4 b) { a = a + b; return a; }

RTD float abs(float a) { return RT_FABS(a); }
RTD int abs(int a) { return a < 0 ? -a : a; }
RTD float min(float a, float b) { return a < b ? a : b; }
RTD float max(float a, float b) { return a > b ? a : b; }
RTD int min(int a, int b) { return a < b ? a : b; }
RTD int max(int a, int b) { return a > b ? a : b; }
RTD vec3 min(vec3 a, vec3 b) { return vec3(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z)); }
RTD vec3 max(vec3 a, vec3 b) { return vec3(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z)); }
RTD vec3 max(vec3 a, float b) { return vec3(max(a.x, b), max(a.y, b), max(a.z, b)); }
RTD vec2 max(vec2 a, float b) { return vec2(max(a.x, b), max(a.y, b)); }
RTD vec3 abs(vec3 a) { return vec3(abs(a.x), abs(a.y), abs(a.z)); }
RTD float clamp(float v, float lo, float hi) { return min(max(v, lo), hi); }
RTD int clamp(int v, int lo, int hi) { return min(max(v, lo), hi); }
RTD vec3 clamp(vec3 v, float lo, float hi) { return vec3(clamp(v.x, lo, hi), clamp(v.y, lo, hi), clamp(v.z, lo, hi)); }
RTD float mix(float a, float b, float t) { return a + (b - a) * t; }
RTD vec3 mix(vec3 a, vec3 b, float t) { return a + (b - a) * t; }
RTD float sqrt(float a) { return RT_SQRT(a); }
RTD float pow(float a, float b) { return RT_POW(a, b); }
RTD vec3 pow(vec3 a, vec3 b) { return vec3(RT_POW(a.x, b.x), RT_POW(a.y, b.y), RT_POW(a.z, b.z)); }
RTD float exp(float a) { return RT_EXP(a); }
RTD float log(float a) { return RT_LOG(a); }
RTD float exp2(float a) { return RT_EXP2(a); }
RTD float floor(float a) { return RT_FLOOR(a); }
RTD float fract(float a) { return a - RT_FLOOR(a); }
RTD float mod(float a, float b) { return a - b * RT_FLOOR(a / b); }
RTD float sin(float a) { return RT_SIN(a); }
RTD float cos(float a) { return RT_COS(a); }
RTD float acos(float a) { return RT_ACOS(a); }
RTD float atan(float y, float x) { return RT_ATAN2(y, x); }
RTD float sign(float a) { return a > 0.0f ? 1.0f : (a < 0.0f ? -1.0f : 0.0f); }
RTD float step(float edge, float x) { return x < edge ? 0.0f : 1.0f; }
RTD float smoothstep(float e0, float e1, float x)
{
    const float t = clamp((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}
RTD float dot(vec2 a, vec2 b) { return a.x * b.x + a.y * b.y; }
RTD float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
RTD vec3 cross(vec3 a, vec3 b) { return vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
RTD float length(vec2 a) { return sqrt(dot(a, a)); }
RTD float length(vec3 a) { return sqrt(dot(a, a)); }
RTD vec3 normalize(vec3 a)
{
    const float l = length(a);
    return l > 0.0f ? a / l : a;
}
RTD vec3 reflect(vec3 i, vec3 n) { return i - n * (2.0f * dot(n, i)); }
RTD vec3 refract(vec3 i, vec3 n, float eta)
{
    const float d = dot(n, i);
    const float k = 1.0f - eta * eta * (1.0f - d * d);
    if (k < 0.0f)
        return vec3(0.0f);
    return i * eta - n * (eta * d + sqrt(k));
}

} // namespace rtk

#endif
