#include <SDL.h>
#include <SDL_image.h>
#include <SDL_opengl.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>
#include "bombo/collision.h"

namespace bc {
constexpr float PI = 3.14159265358979323846f;
constexpr float TAU = PI * 2.0f;
constexpr float CELL = 520.0f;
constexpr float ROAD = 116.0f;
constexpr float WORLD_LIMIT = 9.0f * CELL;
constexpr float PLAYER_RADIUS = 13.0f;

struct Vec2 { float x=0, y=0; };
static Vec2 operator+(Vec2 a, Vec2 b) { return {a.x+b.x,a.y+b.y}; }
static Vec2 operator-(Vec2 a, Vec2 b) { return {a.x-b.x,a.y-b.y}; }
static Vec2 operator*(Vec2 a, float s) { return {a.x*s,a.y*s}; }
static Vec2& operator+=(Vec2& a, Vec2 b) { a.x+=b.x; a.y+=b.y; return a; }
struct Color { float r=1, g=1, b=1, a=1; };
static float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
static float length(Vec2 v) { return std::sqrt(v.x*v.x + v.y*v.y); }
static Vec2 normalized(Vec2 v) { const float n=length(v); return n>0.0001f ? Vec2{v.x/n,v.y/n} : Vec2{}; }
static float distance(Vec2 a, Vec2 b) { return length({a.x-b.x,a.y-b.y}); }
static float angleTo(Vec2 a, Vec2 b) { return std::atan2(b.y-a.y,b.x-a.x); }
static Vec2 fromAngle(float a) { return {std::cos(a),std::sin(a)}; }

struct Sprite { float x=0,y=0,w=0,h=0; int atlas=0; };
struct Atlas {
    GLuint id=0; int width=0,height=0;
    bool load(const std::string& path) {
        SDL_Surface* loaded=IMG_Load(path.c_str());
        if (!loaded) { std::cerr << "Atlas load failed: " << path << " : " << IMG_GetError() << '\n'; return false; }
        SDL_Surface* rgba=SDL_ConvertSurfaceFormat(loaded,SDL_PIXELFORMAT_RGBA32,0);
        SDL_FreeSurface(loaded);
        if (!rgba) return false;
        width=rgba->w; height=rgba->h;
        glGenTextures(1,&id); glBindTexture(GL_TEXTURE_2D,id);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,rgba->pixels);
        glBindTexture(GL_TEXTURE_2D,0); SDL_FreeSurface(rgba); return true;
    }
    void release() { if(id) glDeleteTextures(1,&id); id=0; }
};

class Renderer {
public:
    int width=1280,height=720; Atlas sprites,ground,extra,walk;
    Vec2 camera{};
    void resize(int w,int h) { width=std::max(1,w); height=std::max(1,h); glViewport(0,0,width,height); }
    void begin() {
        glViewport(0,0,width,height); glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(0,width,height,0,-1,1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glDisable(GL_DEPTH_TEST); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D); glClearColor(0.055f,0.085f,0.085f,1); glClear(GL_COLOR_BUFFER_BIT);
    }
    void end() { glBindTexture(GL_TEXTURE_2D,0); glDisable(GL_TEXTURE_2D); }
    void rect(float x,float y,float w,float h,Color c) {
        glDisable(GL_TEXTURE_2D); glColor4f(c.r,c.g,c.b,c.a); glBegin(GL_QUADS);
        glVertex2f(x,y); glVertex2f(x+w,y); glVertex2f(x+w,y+h); glVertex2f(x,y+h); glEnd(); glEnable(GL_TEXTURE_2D);
    }
    void outline(float x,float y,float w,float h,Color c,float thick=1) {
        rect(x,y,w,thick,c); rect(x,y+h-thick,w,thick,c); rect(x,y,thick,h,c); rect(x+w-thick,y,thick,h,c);
    }
    void circle(float x,float y,float r,Color c,bool filled=true) {
        glDisable(GL_TEXTURE_2D); glColor4f(c.r,c.g,c.b,c.a); glBegin(filled?GL_TRIANGLE_FAN:GL_LINE_LOOP);
        for(int i=0;i<32;i++){float a=TAU*static_cast<float>(i)/32.0f;glVertex2f(x+std::cos(a)*r,y+std::sin(a)*r);} glEnd(); glEnable(GL_TEXTURE_2D);
    }
    void line(float x1,float y1,float x2,float y2,Color c,float thick=2) {
