#include "canvas.h"
#include <iostream>

Canvas::Canvas(int w, int h)
    : width(w), height(h), pixels(w * h)
{}

bool Canvas::convertCoord(int cx, int cy, int& sx, int& sy) const {
     sx = cx + width / 2;
     sy = (height / 2) - cy - 1;

     if (sx < 0 || sx >= width || sy < 0 || sy >= height)
         return false;

    return true;
 }


void Canvas::putPixel(int cx, int cy, const Color& color) {
    pixels[cy * width + cx] = color;
}


Color Canvas::getPixel(int cx, int cy) const {
    return pixels[cy * width + cx];
}
