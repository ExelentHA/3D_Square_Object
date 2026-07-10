#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_image.h>
#include "Vector3.hpp"

struct WindowRenderer
{
    WindowRenderer();
    ~WindowRenderer();
    
    void create(const char* title, int Width, int Height);
    void clean();
    void clear();
    void present();
    void render_rect(Vec3 v);
    void render_line(Vec3 v1, Vec3 v2);
    void render_bg();
    SDL_Renderer *renderer;
    SDL_Window *window;
};


