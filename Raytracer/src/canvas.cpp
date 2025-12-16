#include "canvas.h"
#include <iostream>

Canvas::Canvas(int w, int h)
    : width(w), height(h), pixels(w * h)
{}

// bool Canvas::ConvertCoord(int cx, int cy, int& sx, int& sy) const {
//     sx = cx + width / 2;
//     sy = (height / 2) - cy - 1;

//     if (sx < 0 || sx >= width || sy < 0 || sy >= height)
//         return false;

//     return true;
// }
bool Canvas::ConvertCoord(int cx, int cy, int& sx, int& sy) const {
    sx = cx + width / 2;
    sy = height / 2 - cy - 1;

    if (cx == 0 && cy == 0)
        std::cout << "ConvertCoord origin -> (" << sx << "," << sy << ")\n";

    if (sx < 0 || sx >= width || sy < 0 || sy >= height) {
        std::cout << "ConvertCoord OUT OF RANGE: centered("
                  << cx << "," << cy
                  << ") -> (" << sx << "," << sy << ")\n";
        return false;
    }

    return true;
}


// void Canvas::PutPixel(int cx, int cy, const Color& color) {
//     int sx, sy;
//     if (!ConvertCoord(cx, cy, sx, sy)) return;
//     pixels[sy * width + sx] = color;
// }
void Canvas::PutPixel(int cx, int cy, const Color& color) {
    pixels[cy * width + cx] = color;
}


Color Canvas::GetPixel(int cx, int cy) const {
    return pixels[cy * width + cx];
}
