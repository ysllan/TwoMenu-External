#pragma once

#include <cmath>
#include <float.h>

class Vector3D
{
public:
    float x, y, z;

    Vector3D(void) : x(0.f), y(0.f), z(0.f) {}
    Vector3D(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    Vector3D(const float* clr) { x = clr[0]; y = clr[1]; z = clr[2]; }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) { x = ix; y = iy; z = iz; }
    bool IsValid() const { return std::isfinite(x) && std::isfinite(y) && std::isfinite(z); }

    float operator[](int i) const { return ((float*)this)[i]; }
    float& operator[](int i) { return ((float*)this)[i]; }

    bool operator==(const Vector3D& src) const { return (src.x == x) && (src.y == y) && (src.z == z); }
    bool operator!=(const Vector3D& src) const { return (src.x != x) || (src.y != y) || (src.z != z); }

    Vector3D operator+(const Vector3D& v) const { return Vector3D(x + v.x, y + v.y, z + v.z); }
    Vector3D operator-(const Vector3D& v) const { return Vector3D(x - v.x, y - v.y, z - v.z); }
    Vector3D operator*(const Vector3D& v) const { return Vector3D(x * v.x, y * v.y, z * v.z); }
    Vector3D operator/(const Vector3D& v) const { return Vector3D(x / v.x, y / v.y, z / v.z); }
    Vector3D operator*(float fl) const { return Vector3D(x * fl, y * fl, z * fl); }
    Vector3D operator/(float fl) const { return Vector3D(x / fl, y / fl, z / fl); }

    Vector3D& operator+=(const Vector3D& v) { x += v.x; y += v.y; z += v.z; return *this; }
    Vector3D& operator-=(const Vector3D& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    Vector3D& operator*=(const Vector3D& v) { x *= v.x; y *= v.y; z *= v.z; return *this; }
    Vector3D& operator/=(const Vector3D& v) { x /= v.x; y /= v.y; z /= v.z; return *this; }
    Vector3D& operator*=(float fl) { x *= fl; y *= fl; z *= fl; return *this; }
    Vector3D& operator/=(float fl) { x /= fl; y /= fl; z /= fl; return *this; }

    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float length() const { return Length(); } // Alias para compatibilidade
    float LengthSqr(void) const { return (x * x + y * y + z * z); }
    float Length2D() const { return sqrtf(x * x + y * y); }

    float DistTo(const Vector3D& vOther) const { return (*this - vOther).Length(); }
    float Dot(const Vector3D& vOther) const { return (x * vOther.x + y * vOther.y + z * vOther.z); }

    Vector3D Cross(const Vector3D& v) const {
        return Vector3D(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }

    // Retorna um NOVO vetor normalizado sem alterar o atual
    Vector3D Normalize() const {
        float l = Length();
        if (l != 0.0f) return *this / l;
        return Vector3D(0, 0, 0);
    }

    float NormalizeInPlace() {
        float l = this->Length();
        if (l != 0.0f) { *this /= l; }
        else { x = y = z = 0.0f; }
        return l;
    }
};
