// matrix.h
//3 and 4 degree matrix implementations and associated operations
#pragma once

#include <array>
#include <cassert>
#include <cmath>

struct Vec3 {
    float x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }

    float dot(const Vec3 &o) const { return x * o.x + y * o.y + z * o.z; }

    Vec3 normalized() const {
        float len = std::sqrt(x*x + y*y + z*z);
        assert(len != 0);
        return Vec3(x/len, y/len, z/len);
    }

    Vec3 cross(const Vec3& other) const{
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }
};

struct Vec4 {
    float x, y, z, w;
    Vec4() : x(0), y(0), z(0), w(0) {}
    Vec4(float _x, float _y, float _z, float _w)
        : x(_x), y(_y), z(_z), w(_w) {}
};

struct Mat4 {
    // row-major 4x4
    std::array<float, 16> m;

    Mat4() {
        for (int i = 0; i < 16; i++) m[i] = 0.0f;
    }

    static Mat4 identity() {
        Mat4 I;
        I.m[0] = I.m[5] = I.m[10] = I.m[15] = 1.0f;
        return I;
    }

    float& at(int row, int col) {
        return m[row * 4 + col];
    }
    float at(int row, int col) const {
        return m[row * 4 + col];
    }

    // Matrix * scalar
    Mat4 operator*(float s) const {
        Mat4 out;
        for (int i = 0; i < 16; i++) out.m[i] = m[i] * s;
        return out;
    }

    // Matrix + Matrix
    Mat4 operator+(const Mat4 &o) const {
        Mat4 out;
        for (int i = 0; i < 16; i++) out.m[i] = m[i] + o.m[i];
        return out;
    }

    // Matrix * Matrix
    Mat4 operator*(const Mat4 &o) const {
        Mat4 out;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++) {
                float sum = 0.0f;
                for (int k = 0; k < 4; k++) {
                    sum += at(r, k) * o.at(k, c);
                }
                out.at(r, c) = sum;
            }
        }
        return out;
    }

    // Matrix * Vec4
    Vec4 operator*(const Vec4 &v) const {
        Vec4 out;
        out.x = at(0,0)*v.x + at(0,1)*v.y + at(0,2)*v.z + at(0,3)*v.w;
        out.y = at(1,0)*v.x + at(1,1)*v.y + at(1,2)*v.z + at(1,3)*v.w;
        out.z = at(2,0)*v.x + at(2,1)*v.y + at(2,2)*v.z + at(2,3)*v.w;
        out.w = at(3,0)*v.x + at(3,1)*v.y + at(3,2)*v.z + at(3,3)*v.w;
        return out;
    }
};
