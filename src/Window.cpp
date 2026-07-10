#include "Window.hpp"

WindowRenderer::WindowRenderer()
{
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "Filed to initialize Video. err: " << SDL_GetError() << std::endl; 
    }
}

WindowRenderer::~WindowRenderer()
{ }

void WindowRenderer::create(const char* title, int Width, int Height)
{
    window = SDL_CreateWindow(title, Width, Height, 0);
    if(window == nullptr){
        std::cerr << "Failed to Create window Err: " << SDL_GetError() << std::endl;
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    if(renderer == nullptr)
    {
        std::cerr << "Failed to create renderer Err: " << SDL_GetError() << std::endl;
    }
    SDL_SetRenderDrawColor(renderer, 255, 199, 0, 255); // default bg color
}

void WindowRenderer::clear()
{
    SDL_RenderClear(renderer);
}

void WindowRenderer::present()
{
    SDL_RenderPresent(renderer);
}

// Draw a rectangle
void WindowRenderer::render_rect(Vec3 v)
{
    // use translate screen
    int r = 0xff;
    int g = 0x00;
    int b = 0x00;
    SDL_FRect rect;
    rect.x = v.x;
    rect.y = v.y;
    rect.h = rect.w = 2*3;
    SDL_RenderRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void WindowRenderer::render_line(Vec3 v1, Vec3 v2)
{
    
    SDL_SetRenderDrawColor(renderer, 255, 199, 0, 255);
    SDL_RenderLine(renderer, v1.x, v1.y, v2.x, v2.y);
}

void WindowRenderer::render_bg()
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // default bg color
}

void WindowRenderer::clean()
{
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
}


