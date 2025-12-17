#include "main.h"


//Ray-sphere intersection. returns t1, t2. returns inf,inf if no interations
std::pair<float,float> intersectRaySphere(const Vec3 &O, const Vec3 &D, const Sphere &s){
    Vec3 CO = O - s.center;
    float a = D.dot(D);
    float b = 2.0f * CO.dot(D);
    float c = CO.dot(CO) - s.radius * s.radius;

    float disc = b*b - 4*a*c;
    if(disc < 0){
        return {
            std::numeric_limits<float>::infinity(),
            std::numeric_limits<float>::infinity()
        };
    }
    float sqrt_disc = std::sqrt(disc);
    float t1 = (-b  + sqrt_disc) / (2*a);
    float t2 = (-b  - sqrt_disc) / (2*a);
    return {t1, t2};
}

//trace a ray O + t D between t_min and t_max. return color of closest sphere or bg
Color traceRay(const Vec3 &O, const Vec3 &D, float t_min, float t_max, const Scene& scene, int recursion_depth){
        auto [closest_sphere, closest_t] = closest_Intersect(O, D, t_min, t_max, scene);
        if(!closest_sphere){
            return scene.background_color;
        }
        //compute local color
        Vec3 P = O + D * closest_t; // compute intersection
        Vec3 N = P - closest_sphere->center; //compute sphere normal @ intersection
        N = N.normalized();
        Color local_color = closest_sphere->color * computeLighting(P, N, scene, D * -1, closest_sphere->specular);
        
        //if at recursion limit or non-reflective, done
        float reflectivity = closest_sphere->reflective;
        if(recursion_depth <= 0 || reflectivity <= 0){
            return local_color;
        }

        //compute reflected color
        Vec3 R = reflectRay(D * -1, N);
        Color reflected_color = traceRay(P, R, 0.001, std::numeric_limits<float>::infinity(), scene, recursion_depth - 1);
        return local_color * (1 - reflectivity) + reflected_color * reflectivity;
}

std::pair<const Sphere*,float> closest_Intersect(const Vec3 &O, const Vec3 &D, float t_min, float t_max, const Scene& scene){
   float closest_t = std::numeric_limits<float>::infinity();
   const Sphere *closest_sphere = nullptr;

   for(const Sphere &s: scene.spheres){
            auto [t1, t2] = intersectRaySphere(O, D, s);
            if(t1>=t_min && t1<=t_max && t1<closest_t){
                closest_t = t1;
                closest_sphere = &s;
            }
            if (t2 >= t_min && t2 <= t_max && t2 < closest_t) {
            closest_t = t2;
            closest_sphere = &s;
            }
        }
    
    return std::make_pair(closest_sphere, closest_t);
}

//P -> point
//N -> Normal
//V -> vector pointing from obj
//s -> sphere specular exp
float computeLighting(Vec3 P, Vec3 N, const Scene& scene, Vec3 V, int s){
    float i = 0.0;
    float t_max;
    Vec3 L;
    for(Light light: scene.lights){
        if(light.type == LightType::Ambient){
            i += light.intensity;
        }else{
            if (light.type == LightType::Point){
                L = light.position - P;
                t_max = 1;
            }else{
                L = light.direction;
                t_max = std::numeric_limits<float>::infinity();
            }

            //Shadow Check
            auto [shadow_sphere, shadow_t] = closest_Intersect(P, L, 0.001, t_max, scene);
            if(shadow_sphere != NULL){
                continue;
            }

            //Diffuse
            float diffuseResult = N.dot(L.normalized()); //calculates cos of angle between N and L (normalized)
            if (diffuseResult>0) i += diffuseResult;

            //Specular
            if(s != -1){
                Vec3 R = N * N.dot(L) * 2 - L;
                float specularResult = N.dot(V.normalized());
                if(specularResult>0) i += (float) (light.intensity * pow(specularResult, s)); 
            }
        }
    }
    return i;
}

//simple reflect across normal function
Vec3 reflectRay(Vec3 R, Vec3 N){
    return N * N.dot(R) * 2 - R;
}

CursorState captureCursor(bool relativeMode = false, bool showCursor = true) {
    CursorState state{};

    //Set relative mouse mode, locking cursor to window
    SDL_SetRelativeMouseMode(relativeMode ? SDL_TRUE : SDL_FALSE);

    //show or hide cursor
    SDL_ShowCursor(showCursor ? SDL_ENABLE : SDL_DISABLE);

    if (relativeMode) {
        //relative mode -> motion deltas
        state.buttons = SDL_GetRelativeMouseState(&state.dx, &state.dy);
        state.x, state.y = 0;
    }else {
        //absolute mode -> screen position
        state.buttons = SDL_GetMouseState(&state.x, &state.y);
        state.dx, state.dy = 0;
    }

    return state;
}

void renderSceneChunk(Canvas& canvas, const Scene& scene, Camera& camera, int startRow, int endRow, int Cw, int Ch, float Vw, float Vh, float d) {
    for (int py = startRow; py < endRow; py++) {
        for (int px = 0; px < Cw; px++) {

            float cx = (px - Cw / 2.0f);
            float cy = (Ch / 2.0f - py - 1);

            float Vx = cx * (Vw / Cw);
            float Vy = cy * (Vh / Ch);

            //compute ray direction in world space
            Vec3 D = (camera.forward() * d + camera.right() * Vx + camera.up() * Vy).normalized();

            Color color = traceRay(
                camera.position,
                D,
                1.0f,
                std::numeric_limits<float>::infinity(),
                scene,
                3
            );

            canvas.putPixel(px, py, color);
        }
    }
}

void renderScene(Canvas& canvas, const Scene& scene, Camera& camera, int Cw, int Ch, float Vw, float Vh, float d) {
    const int num_threads = std::thread::hardware_concurrency();//get num of threads
    std::vector<std::thread> threads;

    int chunkHeight = Ch / num_threads;//divide canvas into chunks
    int remainingRows = Ch % num_threads;//handle remainder rows

    int startRow = 0;
    for (int i = 0; i < num_threads; i++) {
        int endRow = startRow + chunkHeight;
        if (i == num_threads - 1) {
            endRow += remainingRows; //last thread handles remainder
        }

        threads.emplace_back([&, startRow, endRow]() {
            renderSceneChunk(canvas, scene, camera, startRow, endRow, Cw, Ch, Vw, Vh, d);
            });
        startRow = endRow;
    }

    for (auto& thread : threads) {
        thread.join();//wait for all threads to finish
    }

}

int main(){
    const int Cw = 1280;
    const int Ch = 720;
    const float aspect = (float)Cw/(float)Ch;
    Canvas canvas(Cw, Ch);

    //viewport
    const float d = 1.0f;
    const float Vh = 1.0f;
    const float Vw = aspect;

    //camera instantiation
    Camera camera;
    camera.position = Vec3(0.0f, 0.0f, 0.0f);
    camera.yaw = 0.0f;
    camera.pitch = 0.0f;

    auto scene = std::make_unique<Scene>();
    scene->background_color = {255, 0, 0, 0};

    //scene objects
    scene->spheres.push_back({ Vec3(-3,-1, 8), 1.0f, Color(255, 255,   0,   0), 100, 0.5f }); // Red sphere
    scene->spheres.push_back({ Vec3(0, -1, 5), 0.5f, Color(255,   0,   0, 255), 500, 0.25f}); // Blue sphere
    scene->spheres.push_back({ Vec3(3, -1, 8), 1.0f, Color(255,   0, 255,   0), 1000, 0.75f }); // Green sphere
    scene->spheres.push_back({ Vec3(0, -30, 50), 50.0f, Color(255, 255, 255, 255), 1000, 0});//big floor sphere

    //scene lights
    scene->lights.push_back({LightType::Ambient, 0.5f, Vec3(0,0,0), Vec3(0,0,0)});
    scene->lights.push_back({LightType::Directional, 0.25f, Vec3(0, 0, 0), Vec3(-1, 0, -1)});
    //scene->lights.push_back({LightType::Point, 1.0f, Vec3(0,10,-5), Vec3(0,0,0)});


    // -------- SDL WINDOW SETUP --------
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Raytracer Output",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        Cw, Ch,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGB24,
        SDL_TEXTUREACCESS_STREAMING,
        Cw, Ch
    );

    if (!texture) {
        std::cerr << "SDL_CreateTexture failed: " << SDL_GetError() << "\n";
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    //Event Loop
    int pitch;
    void* pixels;
    const float mouseSensitivity = 0.002f;
    bool needsRedraw = true;
    bool cursorLocked = false;
    bool running = true;
    SDL_Event e;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = false;

            //check for button press and handle accordingly
            if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case(SDLK_SPACE)://space bar to lock cursor into the window
                        cursorLocked = !cursorLocked;
                        break;

                    case(SDLK_LEFT):
                    case(SDLK_a):
                        camera.moveLeft();
                        break;
                    
                    case(SDLK_RIGHT):
                    case(SDLK_d):
                        camera.moveRight();
                        break;

                    case(SDLK_UP):
                    case(SDLK_w):
                        camera.moveForward();
                        break;

                    case(SDLK_DOWN):
                    case(SDLK_s):
                        camera.moveBackward();
                }
                needsRedraw = true;
            }
        }

        //capture cursor state
        CursorState cursor = captureCursor(cursorLocked, !cursorLocked);

        if (cursorLocked) {
            camera.yaw -= cursor.dx * mouseSensitivity;
            camera.pitch -= cursor.dy * mouseSensitivity;
            needsRedraw = true;
        }

        if (needsRedraw) {
            renderScene(canvas, *scene, camera, Cw, Ch, Vw, Vh, d);

            //update texture
            SDL_LockTexture(texture, nullptr, &pixels, &pitch);
            uint8_t* dst = (uint8_t*)pixels;

            for (int y = 0; y < Ch; y++) {
                for (int x = 0; x < Cw; x++) {
                    Color c = canvas.getPixel(x, y);
                    int idx = y * pitch + x * 3;
                    dst[idx + 0] = c.r;
                    dst[idx + 1] = c.g;
                    dst[idx + 2] = c.b;
                }
            }

            SDL_UnlockTexture(texture);

            SDL_RenderClear(renderer);
            SDL_RenderCopy(renderer, texture, nullptr, nullptr);
            SDL_RenderPresent(renderer);

            needsRedraw = false;
        }
    }

    //SDL cleanup
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;

}
