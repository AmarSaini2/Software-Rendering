#pragma once
#include "canvas.h"
#include "matrix.h"
#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <memory>
#include <mutex>
#include <thread>

//CursorState struct
struct CursorState {
    int x, y, dx, dy;
    uint32_t buttons;
};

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

//camera struct
struct Camera {
    Vec3 position;
    float yaw;
    float pitch;
    float speed;

    Camera() : position(0, 0, 0), yaw(0), pitch(0), speed(0.1f) {}

    Vec3 forward() {
        Vec3 dir;
        dir.x = cos(pitch) * sin(yaw);
        dir.y = sin(pitch);
        dir.z = cos(pitch) * cos(yaw);
        return dir.normalized();
    }

    Vec3 right() {
        Vec3 worldUp(0, 1, 0);
        return forward().cross(worldUp).normalized();
    }

    Vec3 up() {
        return right().cross(forward()).normalized();
    }

    void moveForward() { position = position + forward() * speed; }
    void moveBackward() { position = position - forward() * speed; }
    void moveRight() { position = position + right() * speed; }
    void moveLeft() { position = position - right() * speed; }
    void moveUp() { position = position + Vec3(0, 1, 0) * speed; }
    void moveDown() { position = position - Vec3(0, 1, 0) * speed; }

    void rotate(float deltaYaw, float deltaPitch) {
        yaw += deltaYaw;
        pitch += deltaPitch;

        //clamp pitch to avoid flipping
        if (pitch > 1.5f) pitch = 1.5f;
        if (pitch < -1.5f) pitch = -1.5;
    }
};

std::pair<float,float> intersectRaySphere(const Vec3 &O, const Vec3 &D, const Sphere &s);
Color traceRay(const Vec3 &O, const Vec3 &D, float t_min, float t_max, Scene& scene, int recursion_depth);
float computeLighting(Vec3 P, Vec3 N, const Scene& scene, Vec3 V, int s);
std::pair<const Sphere*,float> closest_Intersect(const Vec3 &O, const Vec3 &D, float t_min, float t_max, const Scene& scene);
Vec3 reflectRay(Vec3 R, Vec3 N);
CursorState captureCursor(bool relativeMode, bool showCursor);
void renderScene(Canvas& canvas, const Scene& scene, const Camera& camera, int Cw, int Ch, float Vw, float Vh, float d);
void renderSceneChunk(Canvas& canvas, const Scene& scene, const Camera& camera, int startRow, int endRow, int Cw, int Ch, float Vw, float Vh, float d);