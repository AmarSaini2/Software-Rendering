#pragma once
#include "canvas.h"
#include "matrix.h"
#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <memory>

//simple sphere struct
struct Sphere{
    Vec3 center;
    float radius;
    Color color;
    int specular;
    float reflective;
};

//light struct
enum LightType {Point, Directional, Ambient};
struct Light{
    LightType type;
    float intensity;
    Vec3 position;
    Vec3 direction;
};

struct Scene{
    std::vector<Sphere> spheres;
    std::vector<Light> lights;
    Color background_color;
};

std::pair<float,float> intersectRaySphere(const Vec3 &O, const Vec3 &D, const Sphere &s);
Color traceRay(const Vec3 &O, const Vec3 &D, float t_min, float t_max, Scene& scene, int recursion_depth);
float computeLighting(Vec3 P, Vec3 N, const Scene& scene, Vec3 V, int s);
std::pair<const Sphere*,float> closest_Intersect(const Vec3 &O, const Vec3 &D, float t_min, float t_max, const Scene& scene);
Vec3 reflectRay(Vec3 R, Vec3 N);