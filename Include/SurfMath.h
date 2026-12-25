#pragma once

#include <assert.h>
#include <memory>
#include <type_traits>

#ifdef NEAR
#undef NEAR
#endif

#ifdef FAR
#undef FAR
#endif

typedef uint32_t u32;
typedef int32_t i32;
typedef uint16_t u16;
typedef int16_t i16;
typedef uint8_t u8;
typedef int8_t i8;

#define ISNAN(x)  ((*(const u32*)&(x) & 0x7F800000) == 0x7F800000 && (*(const u32*)&(x) & 0x7FFFFF) != 0)
#define ISINF(x)  ((*(const uint32_t*)&(x) & 0x7FFFFFFF) == 0x7F800000)

constexpr float K_PI = 3.141592654f;

template<typename To, typename From>
constexpr bool LosesPrecision = std::is_same_v<To, float> && std::is_same_v<From, double>;

template<typename T>
struct Vector2Component
{
    using ElementType = T;
    union
    {
        struct
        {
            T x, y;
        };
        T v[2];
    };

    constexpr Vector2Component() : x((T)0), y((T)0) {}
    constexpr Vector2Component(T _xy) : x(_xy), y(_xy) {}
    constexpr Vector2Component(T _x, T _y) : x(_x), y(_y) {}

    template<typename V>
    constexpr explicit(LosesPrecision<T, V>) Vector2Component(const Vector2Component<V>& _other) : x(static_cast<T>(_other.x)), y(static_cast<T>(_other.y)) {}

    // Double vectors are excluded so they can't get past the explicit conversion above
    template<typename X> requires (!std::is_same_v<X, Vector2Component<double>>)
    Vector2Component(X _xy) : x(static_cast<T>(_xy.x)), y(static_cast<T>(_xy.y)) {}

    Vector2Component& operator*=(T rhs)
    {
        this->x *= rhs;
        this->y *= rhs;
        return *this;
    }

    Vector2Component& operator/=(T rhs)
    {
        this->x /= rhs;
        this->y /= rhs;
        return *this;
    }

    Vector2Component& operator/=(const Vector2Component& rhs)
    {
        this->x /= rhs.x;
        this->y /= rhs.y;
        return *this;
    }
};

template<typename T>
inline constexpr Vector2Component<T> operator+(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return Vector2Component<T>(lhs.x + rhs.x, lhs.y + rhs.y);
}

template<typename T>
inline constexpr Vector2Component<T> operator+(Vector2Component<T> lhs, T rhs) noexcept
{
    return Vector2Component<T>(lhs.x + rhs, lhs.y + rhs);
}

template<typename T>
inline constexpr Vector2Component<T> operator-(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return Vector2Component<T>(lhs.x - rhs.x, lhs.y - rhs.y);
}

template<typename T>
inline constexpr Vector2Component<T> operator-(Vector2Component<T> lhs, T rhs) noexcept
{
    return Vector2Component<T>(lhs.x - rhs, lhs.y - rhs);
}

template<typename T>
inline constexpr Vector2Component<T> operator*(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return Vector2Component<T>(lhs.x * rhs.x, lhs.y * rhs.y);
}

template<typename T>
inline constexpr Vector2Component<T> operator*(Vector2Component<T> lhs, T rhs) noexcept
{
    return Vector2Component<T>(lhs.x * rhs, lhs.y * rhs);
}

template<typename T>
inline constexpr Vector2Component<T> operator*(T lhs, Vector2Component<T> rhs) noexcept
{
    return Vector2Component<T>(lhs * rhs.x, lhs * rhs.y);
}

template<typename T>
inline constexpr Vector2Component<T> operator/(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return Vector2Component<T>(lhs.x / rhs.x, lhs.y / rhs.y);
}

template<typename T>
inline constexpr Vector2Component<T> operator/(Vector2Component<T> lhs, T rhs) noexcept
{
    return Vector2Component<T>(lhs.x / rhs, lhs.y / rhs);
}

template<typename T>
inline constexpr bool operator<(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return lhs.x < rhs.x || lhs.y < rhs.y;
}

template<typename T>
inline constexpr bool operator<(Vector2Component<T> lhs, T rhs) noexcept
{
    return lhs.x < rhs || lhs.y < rhs;
}

template<typename T>
inline constexpr bool operator>(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return lhs.x > rhs.x || lhs.y > rhs.y;
}

template<typename T>
inline constexpr bool operator>(Vector2Component<T> lhs, T rhs) noexcept
{
    return lhs.x > rhs || lhs.y > rhs;
}

template<typename T>
inline constexpr bool operator==(Vector2Component<T> lhs, Vector2Component<T> rhs) noexcept
{
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

template<typename T>
inline constexpr bool operator==(Vector2Component<T> lhs, T rhs) noexcept
{
    return lhs.x == rhs && lhs.y == rhs;
}

using float2 = Vector2Component<float>;
using uint2 = Vector2Component<u32>;
using int2 = Vector2Component<i32>;

static_assert(!std::is_convertible_v<Vector2Component<double>, float2>, "Double to float must be explicit");
static_assert(std::is_convertible_v<float2, Vector2Component<double>>);

constexpr u32 SwzX = 0;
constexpr u32 SwzY = 1;
constexpr u32 SwzZ = 2;
constexpr u32 SwzW = 3;

template <typename T>
struct Vector3Component
{
    using ElementType = T;
    union
    {
        struct
        {
            T x, y, z;
        };
        T v[3];
    };

    constexpr Vector3Component() : x((T)0), y((T)0), z((T)0) {}
    constexpr Vector3Component(T _xyz) : x(_xyz), y(_xyz), z(_xyz) {}
    constexpr Vector3Component(T _x, T _y, T _z) : x(_x), y(_y), z(_z) {}

    template<typename V>
    constexpr Vector3Component(V _x, V _y, V _z) : x(static_cast<T>(_x)), y(static_cast<T>(_y)), z(static_cast<T>(_z)) {}

    template<typename V> requires std::is_constructible_v<T, V>
    constexpr Vector3Component(V _xyz) : x(static_cast<T>(_xyz)), y(static_cast<T>(_xyz)), z(static_cast<T>(_xyz)) {}

    template<typename V>
    constexpr explicit(LosesPrecision<T, V>) Vector3Component(const Vector3Component<V>& _other) : x(static_cast<T>(_other.x)), y(static_cast<T>(_other.y)), z(static_cast<T>(_other.z)) {}

    Vector3Component Swizzle(u32 x, u32 y, u32 z) const noexcept { return Vector3Component{ v[x], v[y], v[z] }; }

    constexpr Vector2Component<T> XY() const noexcept { return Vector2Component<T>{ x, y }; }

    constexpr Vector3Component operator-() const noexcept { return  Vector3Component{ -x, -y, -z }; }

    Vector3Component& operator+=(const Vector3Component& rhs)
    {
        this->x += rhs.x;
        this->y += rhs.y;
        this->z += rhs.z;
        return *this;
    }

    Vector3Component& operator-=(const Vector3Component& rhs)
    {
        this->x -= rhs.x;
        this->y -= rhs.y;
        this->z -= rhs.z;
        return *this;
    }

    Vector3Component& operator*=(T rhs)
    {
        this->x *= rhs;
        this->y *= rhs;
        this->z *= rhs;
        return *this;
    }

    Vector3Component& operator/=(const Vector3Component& rhs)
    {
        this->x /= rhs.x;
        this->y /= rhs.y;
        this->z /= rhs.z;
        return *this;
    }

    Vector3Component& operator/=(T rhs)
    {
        this->x /= rhs;
        this->y /= rhs;
        this->z /= rhs;
        return *this;
    }
};

template<typename T>
inline constexpr Vector3Component<T> operator+(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return Vector3Component<T>(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

template<typename T>
inline constexpr Vector3Component<T> operator+(Vector3Component<T> lhs, T rhs) noexcept
{
    return Vector3Component<T>(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs);
}

template<typename T>
inline constexpr Vector3Component<T> operator-(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return Vector3Component<T>(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

template<typename T>
inline constexpr Vector3Component<T> operator-(Vector3Component<T> lhs, T rhs) noexcept
{
    return Vector3Component<T>(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs);
}

template<typename T>
inline constexpr Vector3Component<T> operator*(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return Vector3Component<T>(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z);
}

template<typename T>
inline constexpr Vector3Component<T> operator*(Vector3Component<T> lhs, T rhs) noexcept
{
    return Vector3Component<T>(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs);
}

template<typename T>
inline constexpr Vector3Component<T> operator*(T lhs, Vector3Component<T> rhs) noexcept
{
    return Vector3Component<T>(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z);
}

template<typename T>
inline constexpr Vector3Component<T> operator/(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return Vector3Component<T>(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z);
}

template<typename T>
inline constexpr Vector3Component<T> operator/(Vector3Component<T> lhs, T rhs) noexcept
{
    return Vector3Component<T>(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs);
}

template<typename T>
inline constexpr bool operator<(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return lhs.x < rhs.x || lhs.y < rhs.y || lhs.z < rhs.z;
}

template<typename T>
inline constexpr bool operator<(Vector3Component<T> lhs, T rhs) noexcept
{
    return lhs.x < rhs || lhs.y < rhs || lhs.z < rhs;
}

template<typename T>
inline constexpr bool operator>(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return lhs.x > rhs.x || lhs.y > rhs.y || lhs.z > rhs.z;
}

template<typename T>
inline constexpr bool operator>(Vector3Component<T> lhs, T rhs) noexcept
{
    return lhs.x > rhs || lhs.y > rhs || lhs.z > rhs;
}

template<typename T>
inline constexpr bool operator==(Vector3Component<T> lhs, Vector3Component<T> rhs) noexcept
{
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
}

template<typename T>
inline constexpr bool operator==(Vector3Component<T> lhs, T rhs) noexcept
{
    return lhs.x == rhs && lhs.y == rhs && lhs.z == rhs;
}

using float3 = Vector3Component<float>;
using double3 = Vector3Component<double>;
using uint3 = Vector3Component<u32>;

static_assert(!std::is_convertible_v<Vector3Component<double>, float3>, "Double to float must be explicit");
static_assert(std::is_convertible_v<float3, Vector3Component<double>>);

template<typename T>
struct Vector4Component
{
    using ElementType = T;
    union
    {
        struct
        {
            T x, y, z, w;
        };    
        struct
        {
            Vector3Component<T> xyz;
            T w;
        };
        T v[4];
    };

    constexpr Vector4Component() : x((T)0), y((T)0), z((T)0), w((T)0) {}
    constexpr Vector4Component(T _xyzw) : x(_xyzw), y(_xyzw), z(_xyzw), w(_xyzw) {}
    constexpr Vector4Component(Vector3Component<T> _f3, T _w = (T)0) : x(_f3.x), y(_f3.y), z(_f3.z), w(_w) {}
    constexpr Vector4Component(T _x, T _y, T _z, T _w) : x(_x), y(_y), z(_z), w(_w) {}

    constexpr Vector4Component operator-() const noexcept { return  Vector4Component{ -x, -y, -z, -w }; }

    Vector4Component& operator+=(const Vector4Component& rhs)
    {
        this->x += rhs.x;
        this->y += rhs.y;
        this->z += rhs.z;
        this->w += rhs.w;
        return *this;
    }

    Vector4Component& operator-=(const Vector4Component& rhs)
    {
        this->x -= rhs.x;
        this->y -= rhs.y;
        this->z -= rhs.z;
        this->w -= rhs.w;
        return *this;
    }

    Vector4Component operator*=(const Vector4Component& rhs)
    {
        this->x *= rhs.x;
        this->y *= rhs.y;
        this->z *= rhs.z;
        this->w *= rhs.w;
        return *this;
    }

    Vector4Component& operator/=(const T rhs)
    {
        x /= rhs;
        y /= rhs;
        z /= rhs;
        w /= rhs;
        return *this;
    }

    Vector4Component& operator/=(const Vector4Component& rhs)
    {
        x /= rhs.x;
        y /= rhs.y;
        z /= rhs.z;
        w /= rhs.w;
        return *this;
    }
};

template<typename T>
inline constexpr Vector4Component<T> operator+(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return Vector4Component<T>(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w);
}

template<typename T>
inline constexpr Vector4Component<T> operator+(Vector4Component<T> lhs, T rhs) noexcept
{
    return Vector4Component<T>(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs, lhs.w + rhs);
}

template<typename T>
inline constexpr Vector4Component<T> operator-(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return Vector4Component<T>(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w);
}

template<typename T>
inline constexpr Vector4Component<T> operator-(Vector4Component<T> lhs, T rhs) noexcept
{
    return Vector4Component<T>(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs, lhs.w - rhs);
}

template<typename T>
inline constexpr Vector4Component<T> operator*(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return Vector4Component<T>(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z, lhs.w * rhs.w);
}

template<typename T>
inline constexpr Vector4Component<T> operator*(Vector4Component<T> lhs, T rhs) noexcept
{
    return Vector4Component<T>(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs, lhs.w * rhs);
}

template<typename T>
inline constexpr Vector4Component<T> operator*(T lhs, Vector4Component<T> rhs) noexcept
{
    return Vector4Component<T>(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z, lhs * rhs.w);
}

template<typename T>
inline constexpr Vector4Component<T> operator/(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return Vector4Component<T>(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z, lhs.w / rhs.w);
}

template<typename T>
inline constexpr Vector4Component<T> operator/(Vector4Component<T> lhs, T rhs) noexcept
{
    return Vector4Component<T>(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs, lhs.w / rhs);
}

template<typename T>
inline constexpr bool operator<(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return lhs.x < rhs.x || lhs.y < rhs.y || lhs.z < rhs.z || lhs.w < rhs.w;
}

template<typename T>
inline constexpr bool operator<(Vector4Component<T> lhs, T rhs) noexcept
{
    return lhs.x < rhs || lhs.y < rhs || lhs.z < rhs || lhs.w < rhs;
}

template<typename T>
inline constexpr bool operator>(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return lhs.x > rhs.x || lhs.y > rhs.y || lhs.z > rhs.z || lhs.w > rhs.w;
}

template<typename T>
inline constexpr bool operator>(Vector4Component<T> lhs, T rhs) noexcept
{
    return lhs.x > rhs || lhs.y > rhs || lhs.z > rhs || lhs.w > rhs;
}

template<typename T>
inline constexpr bool operator==(Vector4Component<T> lhs, Vector4Component<T> rhs) noexcept
{
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z && lhs.w == rhs.w;
}

template<typename T>
inline constexpr bool operator==(Vector4Component<T> lhs, T rhs) noexcept
{
    return lhs.x == rhs && lhs.y == rhs && lhs.z == rhs && lhs.w == rhs;
}

using float4 = Vector4Component<float>;
using u32_4 = Vector4Component<u32>;

struct matrix2
{
    union
    {
        float2 r[2];
        struct
        {
            float _11, _12;
            float _21, _22;
        };
        float m[2][2];
    };

    constexpr matrix2()
        : _11(0), _12(0)
        , _21(0), _22(0)
    {}

    constexpr matrix2(float r0c0, float r0c1, float r1c0, float r1c1)
        : _11(r0c0), _12(r0c1)
        , _21(r1c0), _22(r1c1)
    {}

    constexpr matrix2(float2 r0, float2 r1)
        : _11(r0.x), _12(r0.y)
        , _21(r1.x), _22(r1.y)
    {}
};

struct matrix2x3
{
    union
    {
        float3 r[2];
        struct
        {
            float _11, _12, _13;
            float _21, _22, _23;
        };
        float m[2][3];
    };

    constexpr matrix2x3()
        : _11(0), _12(0), _13(0)
        , _21(0), _22(0), _23(0)
    {}

    constexpr matrix2x3(float3 r0, float3 r1)
        : _11(r0.x), _12(r0.y), _13(r0.z)
        , _21(r1.x), _22(r1.y), _23(r1.z)
    {}
};

struct matrix3x4
{
    union
    {
        float4 r[3];
        struct
        {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
        };
        float m[3][4];
    };

    constexpr matrix3x4()
        : _11(0), _12(0), _13(0), _14(0)
        , _21(0), _22(0), _23(0), _24(0)
        , _31(0), _32(0), _33(0), _34(0)
    {}

    constexpr matrix3x4(float4 r0, float4 r1, float4 r2)
        : _11(r0.x), _12(r0.y), _13(r0.z), _14(r0.w)
        , _21(r1.x), _22(r1.y), _23(r1.z), _24(r1.w)
        , _31(r2.x), _32(r2.y), _33(r2.z), _34(r2.w)
    {}
};

struct matrix
{
    union
    {
        float4 r[4];
        struct
        {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
        float m[4][4];
    };

    constexpr matrix()
        : _11(0), _12(0), _13(0), _14(0)
        , _21(0), _22(0), _23(0), _24(0)
        , _31(0), _32(0), _33(0), _34(0)
        , _41(0), _42(0), _43(0), _44(0)
    {}

    constexpr matrix(float4 r0, float4 r1, float4 r2, float4 r3)
        : _11(r0.x), _12(r0.y), _13(r0.z), _14(r0.w)
        , _21(r1.x), _22(r1.y), _23(r1.z), _24(r1.w)
        , _31(r2.x), _32(r2.y), _33(r2.z), _34(r2.w)
        , _41(r3.x), _42(r3.y), _43(r3.z), _44(r3.w)
    {}

    constexpr matrix(   float __11, float __12, float __13, float __14,
                        float __21, float __22, float __23, float __24,
                        float __31, float __32, float __33, float __34,
                        float __41, float __42, float __43, float __44 )
        : _11(__11), _12(__12), _13(__13), _14(__14)
        , _21(__21), _22(__22), _23(__23), _24(__24)
        , _31(__31), _32(__32), _33(__33), _34(__34)
        , _41(__41), _42(__42), _43(__43), _44(__44)
    {}
};

inline constexpr bool operator==(const matrix& lhs, const matrix& rhs) noexcept
{
    return lhs._11 == rhs._11 && lhs._12 == rhs._12 && lhs._13 == rhs._13 && lhs._14 == rhs._14 &&
        lhs._21 == rhs._21 && lhs._22 == rhs._22 && lhs._23 == rhs._23 && lhs._24 == rhs._24 &&
        lhs._31 == rhs._31 && lhs._32 == rhs._32 && lhs._33 == rhs._33 && lhs._34 == rhs._34 &&
        lhs._41 == rhs._41 && lhs._42 == rhs._42 && lhs._43 == rhs._43 && lhs._44 == rhs._44;
}

constexpr float3 k_Vec3Zero = float3(0);
constexpr float3 k_HalfF3 = float3(0.5f);
constexpr float3 k_FLTMAXF3 = float3(FLT_MAX);
constexpr float3 k_FLTMINF3 = float3(-FLT_MAX);

constexpr float4 k_Vec4Zero = float4(0, 0, 0, 0);
constexpr float4 K_IdentityR0 = float4(1, 0, 0, 0);
constexpr float4 K_IdentityR1 = float4(0, 1, 0, 0);
constexpr float4 K_IdentityR2 = float4(0, 0, 1, 0);
constexpr float4 K_IdentityR3 = float4(0, 0, 0, 1);
constexpr float4 k_FLTMAXF4 = float4(FLT_MAX);
constexpr float4 k_FLTMINF4 = float4(-FLT_MAX);
constexpr float4 k_HalfF4 = float4(0.5f);

inline constexpr matrix2 operator*(matrix2 lhs, float rhs) noexcept
{
    matrix2 m;
    m._11 = lhs._11 * rhs;
    m._12 = lhs._12 * rhs;
    m._21 = lhs._21 * rhs;
    m._22 = lhs._22 * rhs;

    return m;
}

inline constexpr matrix2 operator*(matrix2 lhs, matrix2 rhs) noexcept
{
    return matrix2(
        lhs._11 * rhs._11 + lhs._12 * rhs._21,
        lhs._11 * rhs._12 + lhs._12 * rhs._22,
        lhs._21 * rhs._11 + lhs._22 * rhs._21,
        lhs._21 * rhs._12 + lhs._22 * rhs._22
    );
}

inline constexpr matrix2x3 operator*(matrix2 lhs, matrix2x3 rhs) noexcept
{
    matrix2x3 m;

    m._11 = lhs._11 * rhs._11 + lhs._12 * rhs._21;
    m._12 = lhs._11 * rhs._12 + lhs._12 * rhs._22;
    m._13 = lhs._11 * rhs._13 + lhs._12 * rhs._23;
    m._21 = lhs._21 * rhs._11 + lhs._22 * rhs._21;
    m._22 = lhs._21 * rhs._12 + lhs._22 * rhs._22;
    m._23 = lhs._21 * rhs._13 + lhs._22 * rhs._23;

    return m;
}

inline constexpr matrix operator*(matrix lhs, matrix rhs) noexcept
{
    matrix m;
    // Cache the invariants in registers
    float x = lhs.m[0][0];
    float y = lhs.m[0][1];
    float z = lhs.m[0][2];
    float w = lhs.m[0][3];
    // Perform the operation on the first row
    m.m[0][0] = (rhs.m[0][0] * x) + (rhs.m[1][0] * y) + (rhs.m[2][0] * z) + (rhs.m[3][0] * w);
    m.m[0][1] = (rhs.m[0][1] * x) + (rhs.m[1][1] * y) + (rhs.m[2][1] * z) + (rhs.m[3][1] * w);
    m.m[0][2] = (rhs.m[0][2] * x) + (rhs.m[1][2] * y) + (rhs.m[2][2] * z) + (rhs.m[3][2] * w);
    m.m[0][3] = (rhs.m[0][3] * x) + (rhs.m[1][3] * y) + (rhs.m[2][3] * z) + (rhs.m[3][3] * w);
    // Repeat for all the other rows
    x = lhs.m[1][0];
    y = lhs.m[1][1];
    z = lhs.m[1][2];
    w = lhs.m[1][3];
    m.m[1][0] = (rhs.m[0][0] * x) + (rhs.m[1][0] * y) + (rhs.m[2][0] * z) + (rhs.m[3][0] * w);
    m.m[1][1] = (rhs.m[0][1] * x) + (rhs.m[1][1] * y) + (rhs.m[2][1] * z) + (rhs.m[3][1] * w);
    m.m[1][2] = (rhs.m[0][2] * x) + (rhs.m[1][2] * y) + (rhs.m[2][2] * z) + (rhs.m[3][2] * w);
    m.m[1][3] = (rhs.m[0][3] * x) + (rhs.m[1][3] * y) + (rhs.m[2][3] * z) + (rhs.m[3][3] * w);
    x = lhs.m[2][0];
    y = lhs.m[2][1];
    z = lhs.m[2][2];
    w = lhs.m[2][3];
    m.m[2][0] = (rhs.m[0][0] * x) + (rhs.m[1][0] * y) + (rhs.m[2][0] * z) + (rhs.m[3][0] * w);
    m.m[2][1] = (rhs.m[0][1] * x) + (rhs.m[1][1] * y) + (rhs.m[2][1] * z) + (rhs.m[3][1] * w);
    m.m[2][2] = (rhs.m[0][2] * x) + (rhs.m[1][2] * y) + (rhs.m[2][2] * z) + (rhs.m[3][2] * w);
    m.m[2][3] = (rhs.m[0][3] * x) + (rhs.m[1][3] * y) + (rhs.m[2][3] * z) + (rhs.m[3][3] * w);
    x = lhs.m[3][0];
    y = lhs.m[3][1];
    z = lhs.m[3][2];
    w = lhs.m[3][3];
    m.m[3][0] = (rhs.m[0][0] * x) + (rhs.m[1][0] * y) + (rhs.m[2][0] * z) + (rhs.m[3][0] * w);
    m.m[3][1] = (rhs.m[0][1] * x) + (rhs.m[1][1] * y) + (rhs.m[2][1] * z) + (rhs.m[3][1] * w);
    m.m[3][2] = (rhs.m[0][2] * x) + (rhs.m[1][2] * y) + (rhs.m[2][2] * z) + (rhs.m[3][2] * w);
    m.m[3][3] = (rhs.m[0][3] * x) + (rhs.m[1][3] * y) + (rhs.m[2][3] * z) + (rhs.m[3][3] * w);
    return m;
}

// Util
template<typename T>
inline constexpr T DivideRoundUp(T a, T b) noexcept { return (a + (b - T(1))) / b; }

template<typename T>
inline constexpr T Sqr(T t) noexcept { return t * t; }

inline constexpr float ConvertToRadians(float angle) noexcept { return angle * (K_PI / 180.0f); }
inline constexpr float ConvertToDegrees(float angle) noexcept { return angle * (180.0f / K_PI); }
inline constexpr float3 ConvertToRadians(float3 angles) noexcept { return angles * (K_PI / 180.0f); }
inline constexpr float3 ConvertToDegrees(float3 angles) noexcept { return angles * (180.0f / K_PI); }
inline constexpr bool IsAnyInf(float3 f3) noexcept { return ISINF(f3.x) || ISINF(f3.y) || ISINF(f3.z); }
inline bool ScalarNearEqual(float s1, float s2, float e) noexcept { return fabsf(s1 - s2) <= e; }


template<typename T> inline constexpr T Max(T a, T b) noexcept { return a > b ? a : b; }
template<typename T> inline constexpr T Min(T a, T b) noexcept { return a < b ? a : b; }

template<typename T> inline constexpr T Clamp(T v, T min, T max) noexcept { return Max(Min(v, max), min); }

template<typename T> 
inline constexpr Vector2Component<T> MaxVector(Vector2Component<T> A, Vector2Component<T> B) noexcept { return Vector2Component<T>(Max(A.x, B.x), Max(A.y, B.y)); }

template<typename T>
inline constexpr Vector3Component<T> MaxVector(Vector3Component<T> A, Vector3Component<T> B) noexcept { return Vector3Component<T>(Max(A.x, B.x), Max(A.y, B.y), Max(A.z, B.z)); }

template<typename T>
inline constexpr Vector4Component<T> MaxVector(Vector4Component<T> A, Vector4Component<T> B) noexcept { return Vector4Component<T>(Max(A.x, B.x), Max(A.y, B.y), Max(A.z, B.z), Max(A.w, B.w)); }

template<typename T>
inline constexpr Vector2Component<T> MinVector(Vector2Component<T> A, Vector2Component<T> B) noexcept { return Vector2Component<T>(Min(A.x, B.x), Min(A.y, B.y)); }

template<typename T>
inline constexpr Vector3Component<T> MinVector(Vector3Component<T> A, Vector3Component<T> B) noexcept { return Vector3Component<T>(Min(A.x, B.x), Min(A.y, B.y), Min(A.z, B.z)); }

template<typename T>
inline constexpr Vector4Component<T> MinVector(Vector4Component<T> A, Vector4Component<T> B) noexcept { return Vector4Component<T>(Min(A.x, B.x), Min(A.y, B.y), Min(A.z, B.z), Min(A.w, B.w)); }

inline constexpr float MinElemF4(float4 v) noexcept { return Min(v.x, Min(v.y, Min(v.z, v.w))); }

inline float2 FloorF2(float2 v) noexcept { return float2(floorf(v.x), floorf(v.y)); }
inline float4 FloorF4(float4 v) noexcept { return float4(floorf(v.x), floorf(v.y), floorf(v.z), floorf(v.w)); }

inline u32 FloorToUint(float a) noexcept { return static_cast<u32>(floorf(a)); }
inline u32 CeilToUint(float a) noexcept { return static_cast<u32>(ceilf(a)); }
inline u32 FloorLog2(u32 n) noexcept
{
    u32 ret = 0;
    while (n >>= 1) ++ret;
    return ret;
}

inline float Log2(float Value) noexcept
{
    constexpr float Scale = 1.4426950f; // (1.0f / logf(2.0f))

    return logf(Value) * Scale;
}

inline float2 Log2(float2 Value) noexcept { return float2(Log2(Value.x), Log2(Value.y)); }
inline float3 Log2(float3 Value) noexcept { return float3(Log2(Value.x), Log2(Value.y), Log2(Value.z)); }
inline float4 Log2(float4 Value) noexcept { return float4(Log2(Value.x), Log2(Value.y), Log2(Value.z), Log2(Value.w)); }

inline constexpr float Sign(float f) noexcept
{
    return f >= 0.0f ? 1.0f : -1.0f;
}

template<typename T>
inline constexpr Vector2Component<T> Sign(Vector2Component<T> v) noexcept
{
    return Vector2Component<T>(Sign(v.x), Sign(v.y));
}

template<typename T>
inline constexpr Vector3Component<T> Sign(Vector3Component<T> v) noexcept
{
    return Vector3Component<T>(Sign(v.x), Sign(v.y), Sign(v.z));
}

template<typename T>
inline constexpr Vector4Component<T> Sign(Vector4Component<T> v) noexcept
{
    return Vector4Component<T>(Sign(v.x), Sign(v.y), Sign(v.z), Sign(v.w));
}

// Vector
inline constexpr float3 MultiplyAdd(float3 a, float3 b, float3 c) noexcept
{
    return float3(
        a.x * b.x + c.x,
        a.y * b.y + c.y,
        a.z * b.z + c.z
    );
}

inline constexpr float4 MultiplyAdd(float4 a, float4 b, float4 c) noexcept
{
    return float4(
        a.x * b.x + c.x,
        a.y * b.y + c.y,
        a.z * b.z + c.z,
        a.w * b.w + c.w
    );
}

inline constexpr float3 NegativeMultiplaySubtract(float3 a, float3 b, float3 c) noexcept
{
    return float3(
        c.x - (a.x * b.x),
        c.y - (a.y * b.y),
        c.z - (a.z * b.z)
    );
}

inline constexpr float4 NegativeMultiplaySubtract(float4 a, float4 b, float4 c) noexcept
{
    return float4(
        c.x - (a.x * b.x),
        c.y - (a.y * b.y),
        c.z - (a.z * b.z),
        c.w - (a.w * b.w)
    );
}

inline constexpr float3 NegateF3(float3 f3) noexcept
{
    return float3(-f3.x, -f3.y, -f3.z);
}

inline constexpr float4 MergeXY(float2 a, float2 b) noexcept
{
    return float4(a.x, b.x, a.y, b.y);
}

inline constexpr float4 MergeXY(float3 a, float3 b) noexcept
{
    return float4(a.x, b.x, a.y, b.y);
}

inline constexpr float4 MergeXY(float4 a, float4 b) noexcept
{
    return float4(a.x, b.x, a.y, b.y);
}

inline constexpr float4 MergeZW(float4 a, float4 b) noexcept
{
    return float4(a.z, b.z, a.w, b.w);
}

inline constexpr float3 Cross(float3 a, float3 b) noexcept
{
    return float3(
        (a.y * b.z) - (a.z * b.y),
        (a.z * b.x) - (a.x * b.z),
        (a.x * b.y) - (a.y * b.x)
    );
}

template<typename T>
inline constexpr T Cross3(T a, T b) noexcept
{
    return Cross(a.xyz, b.xyz);
}

inline constexpr float Dot(float2 a, float2 b) noexcept
{
    return a.x * b.x + a.y * b.y;
}

inline constexpr float Dot(float3 a, float3 b) noexcept
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr float Dot(float4 a, float4 b) noexcept
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

template<typename T>
inline constexpr float Dot3(T a, T b) noexcept
{
    return Dot(a.xyz, b.xyz);
}

template<typename T>
inline constexpr T::ElementType LengthSqr(T v) noexcept
{
    return Dot(v, v);
}

template<typename T>
inline T::ElementType Length(T v)
{
    return sqrtf(LengthSqr(v));
}

template<typename T>
inline T::ElementType DistSqr(T a, T b)
{
    return LengthSqr(b - a);
}

template<typename T>
inline T::ElementType Dist(T a, T b)
{
    return Length(b - a);
}

template<typename T>
inline T Normalize(T v)
{
    typename T::ElementType length = Length(v);

    if (length > 0.0f)
    {
        length = 1.0f / length;
    }

    return v * length;
}

inline float ACos(float F)
{
    return acosf(F);
}

inline float2 ACos(float2 V)
{
    return float2{ acosf(V.x), acosf(V.y) };
}

inline float3 ACos(float3 V)
{
    return float3{ acosf(V.x), acosf(V.y), acosf(V.z) };
}

inline float4 ACos(float4 V)
{
    return float4{ acosf(V.x), acosf(V.y), acosf(V.z), acosf(V.w) };
}

inline constexpr bool AllLess(float2 A, float2 B) noexcept
{
    return A.x < B.x && A.y < B.y;
}

inline constexpr bool AllLess(float3 A, float3 B) noexcept
{
    return A.x < B.x && A.y < B.y && A.z < B.z;
}

inline constexpr bool AllLess(float4 A, float4 B) noexcept
{
    return A.x < B.x && A.y < B.y && A.z < B.z && A.w < B.w;
}

inline constexpr bool AllGreater(float2 A, float2 B) noexcept
{
    return A.x > B.x && A.y > B.y;
}

inline constexpr bool AllGreater(float3 A, float3 B) noexcept
{
    return A.x > B.x && A.y > B.y && A.z > B.z;
}

inline constexpr bool AllGreater(float4 A, float4 B) noexcept
{
    return A.x > B.x && A.y > B.y && A.z > B.z && A.w > B.w;
}

template<typename T>
inline constexpr T Lerp(T A, T B, float Alpha) noexcept
{
    T Length = B - A;
    return MultiplyAdd(Length, T(Alpha), A);
}

inline float3 TransformF3(float3 v, matrix m) noexcept
{
    float4 z(v.z);
    float4 y(v.y);
    float4 x(v.x);

    float4 result;
    result = MultiplyAdd(z, m.r[2], m.r[3]);
    result = MultiplyAdd(y, m.r[1], result);
    result = MultiplyAdd(x, m.r[0], result);

    return result.xyz;
}

inline float4 TransformF4(float4 v, matrix m) noexcept
{
    float fX = (m.m[0][0] * v.v[0]) + (m.m[1][0] * v.v[1]) + (m.m[2][0] * v.v[2]) + (m.m[3][0] * v.v[3]);
    float fY = (m.m[0][1] * v.v[0]) + (m.m[1][1] * v.v[1]) + (m.m[2][1] * v.v[2]) + (m.m[3][1] * v.v[3]);
    float fZ = (m.m[0][2] * v.v[0]) + (m.m[1][2] * v.v[1]) + (m.m[2][2] * v.v[2]) + (m.m[3][2] * v.v[3]);
    float fW = (m.m[0][3] * v.v[0]) + (m.m[1][3] * v.v[1]) + (m.m[2][3] * v.v[2]) + (m.m[3][3] * v.v[3]);
    return float4(fX, fY, fZ, fW);
}

inline constexpr matrix3x4 MakeMatrix3x4(matrix m) noexcept
{
    return matrix3x4(m.r[0], m.r[1], m.r[2]);
}

// Rotations
inline float3 GetEulerFromDirection(float3 Direction)
{
    const float Yaw = atan2f(Direction.x, Direction.z);
    const float Pitch = atan2f(-Direction.y, sqrtf(Direction.x * Direction.x + Direction.z * Direction.z));
    return float3{ Pitch, Yaw, 0.0f };
}

// Inverse of GetEulerFromDirection. Matches row 2 of MakeMatrixRotationFromVector,
// so it is independent of roll and already unit length.
inline float3 GetDirectionFromEuler(float3 Euler)
{
    const float cp = cosf(Euler.x);
    const float sp = sinf(Euler.x);
    const float cy = cosf(Euler.y);
    const float sy = sinf(Euler.y);

    return float3{ cp * sy, -sp, cp * cy };
}

// Matrix
inline constexpr matrix MakeMatrixIdentity() noexcept
{
    return matrix(K_IdentityR0, K_IdentityR1, K_IdentityR2, K_IdentityR3);
}

inline constexpr matrix MakeMatrixTranslation(float x, float y, float z) noexcept
{
    return matrix(
        K_IdentityR0,
        K_IdentityR1,
        K_IdentityR2,
        float4(x, y, z, 1.0f)
    );
}

inline constexpr matrix MakeMatrixTranslation(float3 v) noexcept
{
    return MakeMatrixTranslation(v.x, v.y, v.z);
}

inline constexpr matrix MakeMatrixScaling(float x, float y, float z) noexcept
{
    return matrix(K_IdentityR0 * x, K_IdentityR1 * y, K_IdentityR2 * z, K_IdentityR3);
}

inline matrix MakeMatrixRotationNormal(float3 normal, float angleRadians) noexcept
{
    float sinAngle = sinf(angleRadians);
    float cosAngle = cosf(angleRadians);

    float3 A(sinAngle, cosAngle, 1.0f - cosAngle);

    float3 C2(A.z);
    float3 C1(A.y);
    float3 C0(A.x);

    float3 N0(normal.y, normal.z, normal.x);
    float3 N1(normal.z, normal.x, normal.y);

    float3 V0 = (C2 * N0) * N1;
    float3 R0 = MultiplyAdd(C2 * normal, normal, C1);

    float3 R1 = MultiplyAdd(C0, normal, V0);
    float3 R2 = NegativeMultiplaySubtract(C0, normal, V0);

    V0 = R0;
    float4 V1(R1.z, R2.y, R2.z, R1.x);
    float4 V2(R1.y, R2.x, R1.y, R2.x);

    matrix m;
    m.r[0] = float4(V0.x, V1.x, V1.y, 0);
    m.r[1] = float4(V1.z, V0.y, V1.w, 0);
    m.r[2] = float4(V2.x, V2.y, V0.z, 0);
    m.r[3] = K_IdentityR3;

    return m;
}

inline matrix MakeMatrixRotationAxis(float3 axis, float angleRadians) noexcept
{
    assert(axis != k_Vec3Zero);
    assert(!IsAnyInf(axis));

    float3 normal = Normalize(axis);
    return MakeMatrixRotationNormal(normal, angleRadians);
}

inline matrix MakeMatrixRotationFromVector(float3 v) noexcept
{
    float cp = cosf(v.x);
    float sp = sinf(v.x);
    float cy = cosf(v.y);
    float sy = sinf(v.y);
    float cr = cosf(v.z);
    float sr = sinf(v.z);

    matrix m;
    m.m[0][0] = cr * cy + sr * sp * sy;
    m.m[0][1] = sr * cp;
    m.m[0][2] = sr * sp * cy - cr * sy;
    m.m[0][3] = 0.0f;

    m.m[1][0] = cr * sp * sy - sr * cy;
    m.m[1][1] = cr * cp;
    m.m[1][2] = sr * sy + cr * sp * cy;
    m.m[1][3] = 0.0f;

    m.m[2][0] = cp * sy;
    m.m[2][1] = -sp;
    m.m[2][2] = cp * cy;
    m.m[2][3] = 0.0f;

    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    m.m[3][3] = 1.0f;

    return m;
}

inline matrix MakeMatrixRotationFromQuaternion(float4 quaternion)
{
    float4 q0 = quaternion + quaternion;
    float4 q1 = quaternion * q0;

    float4 v0 = float4{ q1.y, q1.x, q1.x, 0.0f };
    float4 v1 = float4{ q1.z, q1.z, q1.y, 0.0f };
    float4 r0 = float4{ 1.0f, 1.0f, 1.0f, 0.0f } - v0;
    r0 -= v1;

    v0 = float4{ quaternion.x, quaternion.x, quaternion.y, quaternion.w };
    v1 = float4{ q0.z, q0.y, q0.z, q0.w };
    v0 *= v1;

    v1 = float4{ quaternion.w };
    float4 v2 = float4{ q0.y, q0.z, q0.x, q0.w };
    v1 *= v2;

    float4 r1 = v0 + v1;
    float4 r2 = v0 - v1;

    v0 = float4{ r1.y, r2.x, r2.y, r1.z };
    v1 = float4{ r1.x, r2.z, r1.x, r2.z };

    return matrix{
        float4{r0.x, v0.x, v0.y, r0.w},
        float4{v0.z, r0.y, v0.w, r0.w},
        float4{v1.x, v1.y, r0.z, r0.w},
        float4{0.0f, 0.0f, 0.0f, 1.0f}
    };
}

// Quaternion
//
// Conventions, matching the matrix code above:
//   Component order is (x, y, z, w), so MakeMatrixRotationFromQuaternion reads w last.
//   Mul(A, B) is A followed by B, the same order as Local * Parent.
//   Left handed, and stored quaternions are assumed unit length.
struct quat
{
    float x, y, z, w;

    constexpr quat() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    constexpr quat(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

    static constexpr quat Identity() noexcept { return quat(0.0f, 0.0f, 0.0f, 1.0f); }
};

inline constexpr quat Mul(quat A, quat B) noexcept
{
    return quat(
        (B.w * A.x) + (B.x * A.w) + (B.y * A.z) - (B.z * A.y),
        (B.w * A.y) - (B.x * A.z) + (B.y * A.w) + (B.z * A.x),
        (B.w * A.z) + (B.x * A.y) - (B.y * A.x) + (B.z * A.w),
        (B.w * A.w) - (B.x * A.x) - (B.y * A.y) - (B.z * A.z)
    );
}

// The inverse, for a unit quaternion.
inline constexpr quat Conjugate(quat Q) noexcept
{
    return quat(-Q.x, -Q.y, -Q.z, Q.w);
}

inline quat Normalize(quat Q) noexcept
{
    float Length = sqrtf((Q.x * Q.x) + (Q.y * Q.y) + (Q.z * Q.z) + (Q.w * Q.w));

    if (Length > 0.0f)
    {
        Length = 1.0f / Length;
    }

    return quat(Q.x * Length, Q.y * Length, Q.z * Length, Q.w * Length);
}

inline float3 Rotate(quat Q, float3 V) noexcept
{
    const float3 Axis{ Q.x, Q.y, Q.z };
    const float3 T = Cross(Axis, V) * 2.0f;

    return V + (T * Q.w) + Cross(Axis, T);
}

inline quat QuatFromAxisAngle(float3 Axis, float Radians) noexcept
{
    const float Half = Radians * 0.5f;
    const float Sin = sinf(Half);
    const float3 Normal = Normalize(Axis);

    return quat(Normal.x * Sin, Normal.y * Sin, Normal.z * Sin, cosf(Half));
}

// Applies Z, then X, then Y, so this is an exact match for MakeMatrixRotationFromVector.
inline quat QuatFromEuler(float3 Euler) noexcept
{
    Euler *= 0.5f;
    const float cp = cosf(Euler.x);
    const float sp = sinf(Euler.x);
    const float cy = cosf(Euler.y);
    const float sy = sinf(Euler.y);
    const float cr = cosf(Euler.z);
    const float sr = sinf(Euler.z);

    return quat(
        (cr * sp * cy) + (sr * cp * sy),
        (cr * cp * sy) - (sr * sp * cy),
        (sr * cp * cy) - (cr * sp * sy),
        (cr * cp * cy) + (sr * sp * sy)
    );
}

// Display and serialization only. A euler triple cannot hold the yaw/roll split
// at +-90 degrees of pitch, so the round trip is lossy there by construction.
inline float3 QuatToEuler(quat Q) noexcept
{
    const float SinPitch = Clamp(2.0f * ((Q.x * Q.w) - (Q.y * Q.z)), -1.0f, 1.0f);
    const float Pitch = asinf(SinPitch);

    if (fabsf(SinPitch) < 0.9999f)
    {
        const float Yaw = atan2f(2.0f * ((Q.x * Q.z) + (Q.y * Q.w)), 1.0f - (2.0f * ((Q.x * Q.x) + (Q.y * Q.y))));
        const float Roll = atan2f(2.0f * ((Q.x * Q.y) + (Q.z * Q.w)), 1.0f - (2.0f * ((Q.x * Q.x) + (Q.z * Q.z))));

        return float3{ Pitch, Yaw, Roll };
    }

    // Yaw and roll share an axis here, so fold both into yaw and zero the roll.
    const float Yaw = atan2f(-2.0f * ((Q.x * Q.z) - (Q.y * Q.w)), 1.0f - (2.0f * ((Q.y * Q.y) + (Q.z * Q.z))));

    return float3{ Pitch, Yaw, 0.0f };
}

inline quat QuatFromDirection(float3 Forward, float3 Up) noexcept
{
    const float3 F = Normalize(Forward);
    const float3 R = Normalize(Cross(Up, F));
    const float3 U = Cross(F, R);

    // R, U and F are the rows of the rotation matrix.
    const float Trace = R.x + U.y + F.z;

    if (Trace > 0.0f)
    {
        const float S = sqrtf(Trace + 1.0f) * 2.0f;
        return Normalize(quat((U.z - F.y) / S, (F.x - R.z) / S, (R.y - U.x) / S, S * 0.25f));
    }

    if (R.x > U.y && R.x > F.z)
    {
        const float S = sqrtf(1.0f + R.x - U.y - F.z) * 2.0f;
        return Normalize(quat(S * 0.25f, (U.x + R.y) / S, (F.x + R.z) / S, (U.z - F.y) / S));
    }

    if (U.y > F.z)
    {
        const float S = sqrtf(1.0f + U.y - R.x - F.z) * 2.0f;
        return Normalize(quat((U.x + R.y) / S, S * 0.25f, (F.y + U.z) / S, (F.x - R.z) / S));
    }

    const float S = sqrtf(1.0f + F.z - R.x - U.y) * 2.0f;
    return Normalize(quat((F.x + R.z) / S, (F.y + U.z) / S, S * 0.25f, (R.y - U.x) / S));
}

inline quat QuatFromRotationMatrix(const matrix& M) noexcept
{
    const float R00 = M.m[0][0], R01 = M.m[0][1], R02 = M.m[0][2];
    const float R10 = M.m[1][0], R11 = M.m[1][1], R12 = M.m[1][2];
    const float R20 = M.m[2][0], R21 = M.m[2][1], R22 = M.m[2][2];

    if (R22 <= 0.0f)
    {
        const float Diff10 = R11 - R00;
        const float OneMinus22 = 1.0f - R22;
        if (Diff10 <= 0.0f)
        {
            const float FourXSq = OneMinus22 - Diff10;
            const float Inv = 0.5f / sqrtf(FourXSq);
            return Normalize(quat(FourXSq * Inv, (R01 + R10) * Inv, (R02 + R20) * Inv, (R12 - R21) * Inv));
        }

        const float FourYSq = OneMinus22 + Diff10;
        const float Inv = 0.5f / sqrtf(FourYSq);
        return Normalize(quat((R01 + R10) * Inv, FourYSq * Inv, (R12 + R21) * Inv, (R20 - R02) * Inv));
    }

    const float Sum10 = R11 + R00;
    const float OnePlus22 = 1.0f + R22;
    if (Sum10 <= 0.0f)
    {
        const float FourZSq = OnePlus22 - Sum10;
        const float Inv = 0.5f / sqrtf(FourZSq);
        return Normalize(quat((R02 + R20) * Inv, (R12 + R21) * Inv, FourZSq * Inv, (R01 - R10) * Inv));
    }

    const float FourWSq = OnePlus22 + Sum10;
    const float Inv = 0.5f / sqrtf(FourWSq);
    return Normalize(quat((R12 - R21) * Inv, (R20 - R02) * Inv, (R01 - R10) * Inv, FourWSq * Inv));
}

inline bool DecomposeMatrix(const matrix& M, float3& OutPosition, quat& OutRotation, float3& OutScale) noexcept
{
    float3 Axes[3] = { M.r[0].xyz, M.r[1].xyz, M.r[2].xyz };
    OutScale = float3{ Length(Axes[0]), Length(Axes[1]), Length(Axes[2]) };
    if (OutScale.x < 1e-6f || OutScale.y < 1e-6f || OutScale.z < 1e-6f)
    {
        return false;
    }

    Axes[0] /= OutScale.x;
    Axes[1] /= OutScale.y;
    Axes[2] /= OutScale.z;

    if (Dot(Cross(Axes[0], Axes[1]), Axes[2]) < 0.0f)
    {
        OutScale.x = -OutScale.x;
        Axes[0] = -Axes[0];
    }

    matrix Rotation = MakeMatrixIdentity();
    Rotation.r[0] = float4(Axes[0], 0.0f);
    Rotation.r[1] = float4(Axes[1], 0.0f);
    Rotation.r[2] = float4(Axes[2], 0.0f);

    OutPosition = M.r[3].xyz;
    OutRotation = QuatFromRotationMatrix(Rotation);
    return true;
}

inline quat Slerp(quat A, quat B, float Alpha) noexcept
{
    float CosOmega = (A.x * B.x) + (A.y * B.y) + (A.z * B.z) + (A.w * B.w);

    // Double cover, so negate B to take the short way round.
    if (CosOmega < 0.0f)
    {
        B = quat(-B.x, -B.y, -B.z, -B.w);
        CosOmega = -CosOmega;
    }

    float WeightA = 1.0f - Alpha;
    float WeightB = Alpha;

    if (CosOmega < 0.9995f)
    {
        const float Omega = acosf(CosOmega);
        const float InvSinOmega = 1.0f / sinf(Omega);

        WeightA = sinf(WeightA * Omega) * InvSinOmega;
        WeightB = sinf(WeightB * Omega) * InvSinOmega;
    }

    return Normalize(quat(
        (A.x * WeightA) + (B.x * WeightB),
        (A.y * WeightA) + (B.y * WeightB),
        (A.z * WeightA) + (B.z * WeightB),
        (A.w * WeightA) + (B.w * WeightB)
    ));
}

inline matrix MakeMatrixRotationFromQuaternion(quat Q) noexcept
{
    return MakeMatrixRotationFromQuaternion(float4(Q.x, Q.y, Q.z, Q.w));
}

inline constexpr matrix TransposeMatrix(matrix m) noexcept
{
    matrix p;
    p.r[0] = MergeXY(m.r[0], m.r[2]);
    p.r[1] = MergeXY(m.r[1], m.r[3]);
    p.r[2] = MergeZW(m.r[0], m.r[2]);
    p.r[3] = MergeZW(m.r[1], m.r[3]);

    matrix mt;
    mt.r[0] = MergeXY(p.r[0], p.r[1]);
    mt.r[1] = MergeZW(p.r[0], p.r[1]);
    mt.r[2] = MergeXY(p.r[2], p.r[3]);
    mt.r[3] = MergeZW(p.r[2], p.r[3]);

    return mt;
}

inline constexpr float Matrix2Determinant(matrix2 m) noexcept
{
    return 1.0f / (m._11 * m._22 - m._12 * m._21);
}

inline constexpr matrix2 Matrix2Adjugate(matrix2 m) noexcept
{
    return matrix2(m._22, -m._12, -m._21, m._11);
}

inline matrix2 InverseMatrix2(matrix2 m, float* outDeterminant = nullptr) noexcept
{
    const float det = Matrix2Determinant(m);
    if (outDeterminant != nullptr)
        *outDeterminant = det;
    return Matrix2Adjugate(m) * det;
}

#define SWIZZLEF4(f, c0, c1, c2, c3) float4(f.c0, f.c1, f.c2, f.c3)

inline matrix InverseMatrix(matrix m, float* outDeterminant = nullptr) noexcept
{
    matrix mt = TransposeMatrix(m);

    float4 v0[4], v1[4];
    v0[0] = SWIZZLEF4(mt.r[2], x, x, y, y);
    v1[0] = SWIZZLEF4(mt.r[3], z, w, z, w);
    v0[1] = SWIZZLEF4(mt.r[0], x, x, y, y);
    v1[1] = SWIZZLEF4(mt.r[1], z, w, z, w);
    v0[2] = float4(mt.r[2].x, mt.r[2].z, mt.r[0].x, mt.r[0].z);
    v1[2] = float4(mt.r[3].y, mt.r[3].w, mt.r[1].y, mt.r[1].w);

    float4 d0 = v0[0] * v1[0];
    float4 d1 = v0[1] * v1[1];
    float4 d2 = v0[2] * v1[2];

    v0[0] = SWIZZLEF4(mt.r[2], z, w, z, w);
    v1[0] = SWIZZLEF4(mt.r[3], x, x, y, y);
    v0[1] = SWIZZLEF4(mt.r[0], z, w, z, w);
    v1[1] = SWIZZLEF4(mt.r[1], x, x, y, y);
    v0[2] = float4(mt.r[2].y, mt.r[2].w, mt.r[0].y, mt.r[0].w);
    v1[2] = float4(mt.r[3].x, mt.r[3].z, mt.r[1].x, mt.r[1].z);

    d0 = NegativeMultiplaySubtract(v0[0], v1[0], d0);
    d1 = NegativeMultiplaySubtract(v0[1], v1[1], d1);
    d2 = NegativeMultiplaySubtract(v0[2], v1[2], d2);

    v0[0] = SWIZZLEF4(mt.r[1], y, z, x, y);
    v1[0] = float4(d2.y, d0.y, d0.w, d0.x);
    v0[1] = SWIZZLEF4(mt.r[0], z, x, y, x);
    v1[1] = float4(d0.w, d2.y, d0.y, d0.z);
    v0[2] = SWIZZLEF4(mt.r[3], y, z, x, y);
    v1[2] = float4(d2.w, d1.y, d1.w, d1.x);
    v0[3] = SWIZZLEF4(mt.r[2], z, x, y, x);
    v1[3] = float4(d1.w, d2.w, d1.y, d1.z);

    float4 c0 = v0[0] * v1[0];
    float4 c2 = v0[1] * v1[1];
    float4 c4 = v0[2] * v1[2];
    float4 c6 = v0[3] * v1[3];

    v0[0] = SWIZZLEF4(mt.r[1], z, w, y, z);
    v1[0] = float4(d0.w, d0.x, d0.y, d2.x);
    v0[1] = SWIZZLEF4(mt.r[0], w, z, w, y);
    v1[1] = float4(d0.z, d0.y, d2.x, d0.x);
    v0[2] = SWIZZLEF4(mt.r[3], z, w, y, z);
    v1[2] = float4(d1.w, d1.x, d1.y, d2.z);
    v0[3] = SWIZZLEF4(mt.r[2], w, z, w, y);
    v1[3] = float4(d1.z, d1.y, d2.z, d1.x);

    c0 = NegativeMultiplaySubtract(v0[0], v1[0], c0);
    c2 = NegativeMultiplaySubtract(v0[1], v1[1], c2);
    c4 = NegativeMultiplaySubtract(v0[2], v1[2], c4);
    c6 = NegativeMultiplaySubtract(v0[3], v1[3], c6);

    v0[0] = SWIZZLEF4(mt.r[1], w, x, w, x);
    v1[0] = float4(d0.z, d2.y, d2.x, d0.z);
    v0[1] = SWIZZLEF4(mt.r[0], y, w, x, z);
    v1[1] = float4(d2.y, d0.x, d0.w, d2.x);
    v0[2] = SWIZZLEF4(mt.r[3], w, x, w, x);
    v1[2] = float4(d1.z, d2.w, d2.z, d1.z);
    v0[3] = SWIZZLEF4(mt.r[2], y, w, x, z);
    v1[3] = float4(d2.w, d1.x, d1.w, d2.z);

    float4 c1 = NegativeMultiplaySubtract(v0[0], v1[0], c0);
    float4 c3 = MultiplyAdd(v0[1], v1[1], c2);
    float4 c5 = NegativeMultiplaySubtract(v0[2], v1[2], c4);
    float4 c7 = MultiplyAdd(v0[3], v1[3], c6);

    c0 = MultiplyAdd(v0[0], v1[0], c0);
    c2 = NegativeMultiplaySubtract(v0[1], v1[1], c2);
    c4 = MultiplyAdd(v0[2], v1[2], c4);
    c6 = NegativeMultiplaySubtract(v0[3], v1[3], c6);

    matrix r;
    r.r[0] = float4(c0.x, c1.y, c0.z, c1.w);
    r.r[1] = float4(c2.x, c3.y, c2.z, c3.w);
    r.r[2] = float4(c4.x, c5.y, c4.z, c5.w);
    r.r[3] = float4(c6.x, c7.y, c6.z, c7.w);

    float determinant = Dot(r.r[0], mt.r[0]);

    if (outDeterminant)
        *outDeterminant = determinant;

    float reciprocal = 1.0f / determinant;

    matrix result;
    result.r[0] = r.r[0] * reciprocal;
    result.r[1] = r.r[1] * reciprocal;
    result.r[2] = r.r[2] * reciprocal;
    result.r[3] = r.r[3] * reciprocal;

    return result;
}

inline matrix MakeMatrixLookToLH(float3 eyePos, float3 eyeDir, float3 up) noexcept
{
    assert(eyeDir != k_Vec3Zero);
    assert(!IsAnyInf(eyeDir));
    assert(up != k_Vec3Zero);
    assert(!IsAnyInf(up));

    float3 R2 = Normalize(eyeDir);
    float3 R0 = Cross(up, R2);
    R0 = Normalize(R0);

    float3 R1 = Cross(R2, R0);
    float3 NegEyePos = NegateF3(eyePos);

    float D0 = Dot(R0, NegEyePos);
    float D1 = Dot(R1, NegEyePos);
    float D2 = Dot(R2, NegEyePos);

    matrix m;
    m.r[0] = float4(R0, D0);
    m.r[1] = float4(R1, D1);
    m.r[2] = float4(R2, D2);
    m.r[3] = K_IdentityR3;

    return TransposeMatrix(m);
}

inline matrix MakeMatrixLookAtLH(float3 eye, float3 at, float3 up) noexcept
{
    float3 eyeDir = at - eye;
    return MakeMatrixLookToLH(eye, eyeDir, up);
}

inline matrix MakeMatrixPerspectiveFovLH(float fovRadians, float aspectRatio, float nearZ, float farZ) noexcept
{
    assert(nearZ > 0 && farZ > 0);
    assert(!ScalarNearEqual(fovRadians, 0.0f, 0.00001f * 2.0f));
    assert(!ScalarNearEqual(aspectRatio, 0.0f, 0.00001f));
    assert(!ScalarNearEqual(farZ, nearZ, 0.00001f));

    float sinFov = sinf(fovRadians * 0.5f);
    float cosFov = cosf(fovRadians * 0.5f);

    float height = cosFov / sinFov;
    float width = height / aspectRatio;
    float range = farZ / (farZ - nearZ);

    matrix m;
    m.m[0][0] = width;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;

    m.m[1][0] = 0.0f;
    m.m[1][1] = height;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;

    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = range;
    m.m[2][3] = 1.0f;

    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -range * nearZ;
    m.m[3][3] = 0.0f;

    return m;
}

// Maps nearZ to 1 and farZ to 0, which spreads float depth precision evenly over distance. Needs GREATER depth tests and a clear to 0.
inline matrix MakeMatrixPerspectiveFovReversedLH(float fovRadians, float aspectRatio, float nearZ, float farZ) noexcept
{
    matrix m = MakeMatrixPerspectiveFovLH(fovRadians, aspectRatio, nearZ, farZ);

    const float range = nearZ / (nearZ - farZ);
    m.m[2][2] = range;
    m.m[3][2] = -range * farZ;

    return m;
}

inline matrix makeMatrixOrthographicOffCentreLH(float left, float right, float bottom, float top, float nearZ, float farZ) noexcept
{
    assert(!ScalarNearEqual(right, left, 0.00001f));
    assert(!ScalarNearEqual(top, bottom, 0.00001f));
    assert(!ScalarNearEqual(nearZ, farZ, 0.00001f));

    float rcpWidth = 1.0f / (right - left);
    float rcpHeight = 1.0f / (top - bottom);
    float range = 1.0f / (farZ - nearZ);

    matrix m = matrix();
    m.m[0][0] = rcpWidth + rcpWidth;
    m.m[1][1] = rcpHeight + rcpHeight;
    m.m[2][2] = range;

    m.m[3][0] = -(left + right) * rcpWidth;
    m.m[3][1] = -(top + bottom) * rcpHeight;
    m.m[3][2] = -range * nearZ;
    m.m[3][3] = 1.0f;

    return m;
}

struct Plane
{
    float3 Normal;
    float Distance;

    constexpr Plane()
        : Normal(0.0f)
        , Distance(0.0f)
    {}

    constexpr Plane(float3 normal, float distance)
        : Normal(normal)
        , Distance(distance)
    {}

    Plane(float3 normal, float3 origin)
        : Normal(normal)
    {
        Distance = Dot(normal, origin);
    }

    constexpr bool IsValid() const noexcept
    {
        return Normal.x != 0.0f || Normal.y != 0.0f || Normal.z != 0.0f;
    }

    constexpr float GetSignedDistance(float3 point) const noexcept
    {
        return Dot(Normal, point) - Distance;
    }
};

struct Frustum
{
    enum FrustumPlanes
    {
        TOP, RIGHT, BOTTOM, LEFT, NEAR, FAR, COUNT
    };

    Plane Planes[COUNT] = {};
};

inline Frustum MakeWorldFrustum(float3 position, float3 forward, float3 up, float verticalFOVRad, float aspectRatio, float zNear, float zFar)
{
    const float halfHeight = tanf(verticalFOVRad * 0.5f) * zFar;
    const float halfWidth = halfHeight * aspectRatio;
    const float3 right = Normalize(Cross(up, forward));

    up = Normalize(Cross(right, forward));

    const float3 frontNear = forward * zNear;
    const float3 frontFar = forward * zFar;
    const float3 halfRight = right * halfWidth;
    const float3 halfUp = up * halfHeight;

    Frustum frustum;

    frustum.Planes[Frustum::NEAR] = Plane{ forward, position + frontNear };
    frustum.Planes[Frustum::FAR] = Plane{ -forward, position + frontFar };
    frustum.Planes[Frustum::RIGHT] = Plane{ Normalize(Cross(frontFar - halfRight, up)), position };
    frustum.Planes[Frustum::LEFT] = Plane{ Normalize(Cross(up, frontFar + halfRight)), position };
    frustum.Planes[Frustum::TOP] = Plane{ Normalize(Cross(right, frontFar - halfUp)), position };
    frustum.Planes[Frustum::BOTTOM] = Plane{ Normalize(Cross(frontFar + halfUp, right)), position };

    return frustum;
}

inline Frustum MakeFrustum(float verticalFOVRad, float aspectRatio, float zNear, float zFar)
{
    return MakeWorldFrustum(k_Vec3Zero, float3{ 0, 0, 1 }, float3{ 0, 1, 0 }, verticalFOVRad, aspectRatio, zNear, zFar);
}

constexpr float3 k_BoxOffsets[8] =
{
    float3( -1.0f, -1.0f,  1.0f ),
    float3(  1.0f, -1.0f,  1.0f ),
    float3(  1.0f,  1.0f,  1.0f ),
    float3( -1.0f,  1.0f,  1.0f ),
    float3( -1.0f, -1.0f, -1.0f ),
    float3(  1.0f, -1.0f, -1.0f ),
    float3(  1.0f,  1.0f, -1.0f ),
    float3( -1.0f,  1.0f, -1.0f ),
};

struct AABB
{
    float3 mins;
    float3 maxs;

    constexpr AABB() : mins(FLT_MAX), maxs(-FLT_MAX) {}
    constexpr AABB(float3 _mins, float3 _maxs) : mins(_mins), maxs(_maxs) {}
    constexpr AABB(const AABB& aabb) : mins(aabb.mins), maxs(aabb.maxs) {}

    constexpr void Grow(float3 p) noexcept
    {
        mins = MinVector(p, mins);
        maxs = MaxVector(p, maxs);
    }

    constexpr void Grow(AABB a) noexcept
    {
        mins = MinVector(mins, a.mins);
        maxs = MaxVector(maxs, a.maxs);
    }

    constexpr bool Invalid() noexcept { return mins > maxs; }

    float3 Origin() const noexcept
    {
        return (mins + maxs) * 0.5f;
    }

    float3 Extents() const noexcept
    {
        return (maxs - mins) * 0.5f;
    }

    void Transform(const matrix& mat) noexcept
    {
        float3 centre = Origin();
        float3 extents = Extents();

        maxs = -FLT_MAX;
        mins = FLT_MAX;

        for (size_t i = 0; i < 8; i++)
            Grow(TransformF3(MultiplyAdd(extents, k_BoxOffsets[i], centre), mat));
    }

    AABB GetTransformed(const matrix& matrix) const noexcept
    {
        const float3 centre = Origin();
        const float3 extents = Extents();

        AABB transformed = *this;
        transformed.Transform(matrix);
        
        return transformed;
    }

    void GetCorners(float3 corners[8]) const noexcept
    {
        const float3 extents = Extents();
        const float3 origin = Origin();

        for (u32 i = 0; i < 8; i++)
        {
            corners[i] = (k_BoxOffsets[i] * extents) + origin;
        }
    }
};

struct BoundingBox
{
    float3 centre;
    float3 extents;

    constexpr BoundingBox() : centre(0), extents(0) {}
    constexpr BoundingBox(float3 _centre, float3 _extents) : centre(_centre), extents(_extents) {}
    BoundingBox(const AABB& aabb)
    {
        centre = aabb.Origin();
        extents = aabb.Extents();
    }

    void InitFromPoints(float3* points, size_t num)
    {
        assert(points && num > 0);

        float3 min = points[0];
        float3 max = points[0];

        for (size_t i = 1; i < num; i++)
        {
            min = MinVector(min, points[i]);
            max = MaxVector(max, points[i]);
        }

        centre = (min + max) * 0.5f;
        extents = (max - min) * 0.5f;
    }

    void GetCorners(float3 corners[8]) const noexcept
    {
        for (size_t i = 0; i < 8; i++)
            corners[i] = MultiplyAdd(extents, k_BoxOffsets[i], centre);
    }
};

struct BoundingFrustum
{
    static constexpr size_t CornerCount = 8;

    float3 centre;
    float4 orientation;

    // Slopes
    float right, left, top, bottom;

    float nearZ, farZ;

    BoundingFrustum(matrix projection)
    {
        CreateFromMatrix(projection);
    }

    inline void CreateFromMatrix(matrix projection) noexcept
    {
        static float4 HomogenousPoints[6] =
        {
            float4(1,  0, 1, 1), // right
            float4(-1,  0, 1, 1), // left
            float4(0,  1, 1, 1), // top
            float4(0, -1, 1, 1), // bottom

            float4(0, 0, 0, 1), // near
            float4(0, 0, 1, 1), // far
        };

        float determinant;
        matrix inverse = InverseMatrix(projection, &determinant);

        float4 points[6];
        for (size_t i = 0; i < 6; i++)
            points[i] = TransformF4(HomogenousPoints[i], inverse);

        centre = k_Vec3Zero;
        orientation = K_IdentityR3;

        points[0] = points[0] * (1.0f / points[0].z);
        points[1] = points[1] * (1.0f / points[1].z);
        points[2] = points[2] * (1.0f / points[2].z);
        points[3] = points[3] * (1.0f / points[3].z);

        right = points[0].x;
        left = points[1].x;
        top = points[2].y;
        bottom = points[3].y;

        points[4] = points[4] * (1.0f / points[4].w);
        points[5] = points[5] * (1.0f / points[5].w);

        nearZ = points[4].z;
        farZ = points[5].z;
    }
};

struct BoundingSphere
{
    float3 Origin;
    float Radius;

    constexpr BoundingSphere()
        : Origin(0.0f)
        , Radius(0.0f)
    {
    }

    constexpr BoundingSphere(const float3& origin, float radius)
        : Origin(origin)
        , Radius(radius)
    {}

    constexpr bool IsForwardOfPlane(const Plane& plane) const noexcept
    {
        return plane.GetSignedDistance(Origin) > -Radius;
    }

    void InitFromPoints(size_t Count, const float3* Points) noexcept
    {
        assert(Count > 0);
        assert(Points);

        float3 MinX, MaxX, MinY, MaxY, MinZ, MaxZ;

        MinX = MaxX = MinY = MaxY = MinZ = MaxZ = *Points;
        //MinX = MaxX = MinY = MaxY = MinZ = MaxZ = float3(0.0f, 0.0f, 0.0f);

        for (size_t PointIt = 1; PointIt < Count; PointIt++)
        {
            float3 Point = Points[PointIt];

            if (Point.x < MinX.x)
                MinX = Point;

            if (Point.x > MaxX.x)
                MaxX = Point;

            if (Point.y < MinY.y)
                MinY = Point;

            if (Point.y > MaxY.y)
                MaxY = Point;

            if (Point.z < MinZ.z)
                MinZ = Point;

            if (Point.z > MaxZ.z)
                MaxZ = Point;
        }

        float DistX = Length(MaxX - MinX);
        float DistY = Length(MaxY - MinY);
        float DistZ = Length(MaxZ - MinZ);

        if (DistX > DistY)
        {
            if (DistX > DistZ)
            {
                Origin = Lerp(MaxX, MinX, 0.5f);
                Radius = DistX * 0.5f;
            }
            else
            {
                Origin = Lerp(MaxZ, MinZ, 0.5f);
                Radius = DistZ * 0.5f;
            }
        }
        else
        {
            if (DistY > DistZ)
            {
                Origin = Lerp(MaxY, MinY, 0.5f);
                Radius = DistY * 0.5f;
            }
            else
            {
                Origin = Lerp(MaxZ, MinZ, 0.5f);
                Radius = DistZ * 0.5f;
            }
        }

        for (size_t PointIt = 0; PointIt < Count; PointIt++)
        {
            float3 Point = Points[PointIt];
            float3 Delta = Point - Origin;

            float Dist = Length(Delta);

            if (Dist > Radius)
            {
                Radius = (Radius + Dist) * 0.5f;
                Origin = Origin + (Delta * ( 1.0f - (Radius / Dist)));
            }
        }
    }
};

inline bool CullFrustumAABB(const Frustum& frustum, const AABB& aabb) noexcept
{
    float3 corners[8];
    aabb.GetCorners(corners);
    for (u32 fp = 0; fp < Frustum::FrustumPlanes::COUNT; fp++)
    {
        const float4 planeVec = float4{ frustum.Planes[fp].Normal, frustum.Planes[fp].Distance };
        const float length = Length(frustum.Planes[fp].Normal);
        for (u32 v = 0; v < 8; v++)
        {
            if ((Dot(planeVec, float4{ corners[v], 1.0f }) / length) < 0.0f)
            {
                return false;
            }
        }
    }

    return true;
}

inline bool CullFrustumSphere(const Frustum& frustum, const BoundingSphere& sphere) noexcept
{
    for (u32 fp = 0u; fp < Frustum::FrustumPlanes::COUNT; fp++)
    {
        if (!sphere.IsForwardOfPlane(frustum.Planes[fp]))
        {
            return true;
        }
    }

    return false;
}

inline bool CullFrustumWorldAABB(const Frustum& frustum, const AABB& aabb, const matrix& view) noexcept
{
    const AABB viewAlignedAABB = aabb.GetTransformed(view);

    return CullFrustumAABB(frustum, viewAlignedAABB);
}

template<typename T>
static constexpr T AlignUpPow2(T size, T alignment) noexcept
{
    const T mask = alignment - 1;
    return (size + mask) & ~mask;
}

