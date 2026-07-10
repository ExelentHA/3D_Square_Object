#include <cmath>
#include "Window.hpp"
#include "vertex.hpp"


const int HIGHT = 700;
const int WIDTH = 700;

Vec3 screen_translate(Vertex v, int sw, int sh);
void Rotate_Vertex_y(Vertex *v, float angle);
void Rotate_Vertex_z(Vertex *v, float angle);

int main(int argc,char* argv[])
{
    const int FPS = 60;
    const int frameDelay = 1000/FPS;
    uint32_t frameStart;
    int frameTime;

    WindowRenderer WINDOW;
    WINDOW.create("Just A Cube", WIDTH, HIGHT);
    
    bool run = true;
    float angle = 0.01f;

    Vertex v1, v2, v3, v4, v5, v6 ,v7 ,v8; // vertex of the cube
    // initialize the vertex points
    v1.Init_Vertex(0.25, 0.25, -0.25);
    v2.Init_Vertex(0.25, -0.25, -0.25);
    v3.Init_Vertex(-0.25, 0.25, -0.25);
    v4.Init_Vertex(-0.25, -0.25, -0.25);
    
    v5.Init_Vertex(0.25, 0.25, 0.25);
    v6.Init_Vertex(0.25, -0.25, 0.25);
    v7.Init_Vertex(-0.25, 0.25, 0.25);
    v8.Init_Vertex(-0.25, -0.25, 0.25);

    SDL_Event event;
    while(run)
    {
        frameStart = SDL_GetTicks();
        
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_EVENT_QUIT)
            run = false;
        }
        WINDOW.render_bg();
        WINDOW.clear();
        // render something

        // do something with the vertex
        Rotate_Vertex_y(&v1, angle);
        Rotate_Vertex_y(&v2, angle);
        Rotate_Vertex_y(&v3, angle);
        Rotate_Vertex_y(&v4, angle);
        Rotate_Vertex_y(&v5, angle);
        Rotate_Vertex_y(&v6, angle);
        Rotate_Vertex_y(&v7, angle);
        Rotate_Vertex_y(&v8, angle);

        Rotate_Vertex_z(&v1, angle);
        Rotate_Vertex_z(&v2, angle);
        Rotate_Vertex_z(&v3, angle);
        Rotate_Vertex_z(&v4, angle);
        Rotate_Vertex_z(&v5, angle);
        Rotate_Vertex_z(&v6, angle);
        Rotate_Vertex_z(&v7,angle);
        Rotate_Vertex_z(&v8, angle);

        // render the vertex
        // WINDOW.render_rect(screen_translate(v1, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v2, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v3, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v4, WIDTH, HIGHT));

        // WINDOW.render_rect(screen_translate(v5, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v6, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v7, WIDTH, HIGHT));
        // WINDOW.render_rect(screen_translate(v8, WIDTH, HIGHT));

        // draw a line connecting 2 vertex
        WINDOW.render_line(screen_translate(v1, WIDTH, HIGHT),screen_translate(v2, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v2, WIDTH, HIGHT), screen_translate(v4, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v4, WIDTH, HIGHT), screen_translate(v3, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v3, WIDTH, HIGHT), screen_translate(v1, WIDTH, HIGHT));

        WINDOW.render_line(screen_translate(v5, WIDTH, HIGHT), screen_translate(v6, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v6, WIDTH, HIGHT), screen_translate(v8, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v8, WIDTH, HIGHT), screen_translate(v7, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v7, WIDTH, HIGHT), screen_translate(v5, WIDTH, HIGHT));

        WINDOW.render_line(screen_translate(v5, WIDTH, HIGHT), screen_translate(v1, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v6, WIDTH, HIGHT), screen_translate(v2, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v8, WIDTH, HIGHT), screen_translate(v4, WIDTH, HIGHT));
        WINDOW.render_line(screen_translate(v7, WIDTH, HIGHT), screen_translate(v3, WIDTH, HIGHT));

        WINDOW.present();

        frameTime = SDL_GetTicks() - frameStart;
        if(frameDelay > frameTime)
            SDL_Delay(frameDelay - frameTime);
    }
    WINDOW.clean();
    return 0;
}

void Rotate_Vertex_y(Vertex *v, float angle) // update the vertex with the angle
{
    float sin = std::sin(angle);
    float cos = std::cos(angle);
    float x = v->v.x;
    float z = v->v.z;
    v->v.x = x*cos - z*sin;
    v->v.z = x*sin + z*cos; 

    // this code block that ive made.. 
    // copilot point that i didnt preserve the value of v.x and v.y
    // resulting on a small value drift during runtime
    // float sin = std::sin(angle);
    // float cos = std::cos(angle);
    // v->v.x = v->v.x*cos - v->v.y*sin;
    // v->v.y = v->v.x*sin + v->v.y*cos;  
}

void Rotate_Vertex_z(Vertex *v, float angle) // update the vertex with the angle
{
    float sin = std::sin(angle);
    float cos = std::cos(angle);
    float x = v->v.x;
    float y = v->v.y;
    v->v.x = x*cos - y*sin;
    v->v.y = x*sin + y*cos; 
}

Vec3 screen_translate(Vertex v, int sw, int sh) // translate it to the screen
{
    // x' = x/z
    // y' = y/z
    Vec3 retv;
    retv.x = ( (v.v.x/ (v.v.z + 1) + 1) / 2) * sw;
    retv.y = (1 - (v.v.y / (v.v.z + 1) + 1) / 2) * sh;
    retv.z = v.v.z;
    return retv;
}
