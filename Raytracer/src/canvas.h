#pragma once
#include <vector>
#include <cstdint>
#include <algorithm>

struct Color {
    uint8_t k, r, g, b;
    Color(): k(255), r(0), g(0), b(0) {}
    Color(uint8_t _k, uint8_t _r, uint8_t _g, uint8_t _b): k(_k)
    {
        //scale RGB & clamp to [0,255]
        r = static_cast<uint8_t>( (_r * _k) / 255 );
        g = static_cast<uint8_t>( (_g * _k) / 255 );
        b = static_cast<uint8_t>( (_b * _k) / 255 );
    }

    static uint8_t clamp(int val){
        if(val<0) return 0;
        if(val>255) return 255;
        return static_cast<uint8_t>(val);
    }

    //addition
    Color operator+(const Color& other) const{
        Color result;
        result.k = clamp(static_cast<int>(k) + other.k);
        result.r = clamp(static_cast<int>(r) + other.r);
        result.g = clamp(static_cast<int>(g) + other.g);
        result.b = clamp(static_cast<int>(b) + other.b);
        return result;
    }

    //multiplying by a float will modify k value and update channels
    Color operator*(const float& other) const{
        Color result;
        result.k = clamp(static_cast<int>(k * other));
        result.r = clamp(static_cast<int>(r * other));
        result.g = clamp(static_cast<int>(g * other));
        result.b = clamp(static_cast<int>(b * other));
        return result;
    }
};

class Canvas {
public:
    int width;
    int height;
    std::vector<Color> pixels;

    Canvas(int w, int h);
    void PutPixel(int cx, int cy, const Color& color);
    Color GetPixel(int x, int y) const;

private:
    //converts centered to actual array index
    inline bool ConvertCoord(int cx, int cy, int& sx, int& sy) const;
};