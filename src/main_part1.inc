#define SDL_MAIN_HANDLED
#include <SDL.h>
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
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "bombo/collision.h"

namespace bc {
constexpr float PI=3.14159265358979323846f;
constexpr float TAU=PI*2.0f;
constexpr float CELL=520.0f;
constexpr float ROAD=116.0f;
constexpr float WORLD_LIMIT=9.0f*CELL;
constexpr float PLAYER_RADIUS=13.0f;
struct Vec2 { float x=0,y=0; };
static Vec2 operator+(Vec2 a,Vec2 b){return {a.x+b.x,a.y+b.y};}
static Vec2 operator-(Vec2 a,Vec2 b){return {a.x-b.x,a.y-b.y};}
static Vec2 operator*(Vec2 a,float s){return {a.x*s,a.y*s};}
static Vec2& operator+=(Vec2& a,Vec2 b){a.x+=b.x;a.y+=b.y;return a;}
struct Color {float r=1,g=1,b=1,a=1;};
static float clampf(float v,float lo,float hi){return std::max(lo,std::min(hi,v));}
static float length(Vec2 v){return std::sqrt(v.x*v.x+v.y*v.y);}
static Vec2 normalized(Vec2 v){float n=length(v);return n>.0001f?Vec2{v.x/n,v.y/n}:Vec2{};}
static float distance(Vec2 a,Vec2 b){return length({a.x-b.x,a.y-b.y});}
static float angleTo(Vec2 a,Vec2 b){return std::atan2(b.y-a.y,b.x-a.x);}
static Vec2 fromAngle(float a){return {std::cos(a),std::sin(a)};}
struct Sprite {float x=0,y=0,w=0,h=0;int atlas=0;};

struct Atlas {
    SDL_Texture* id=nullptr; int width=0,height=0;
    bool load(const std::string& path,SDL_Renderer* renderer){
        if(!renderer)return false;
        SDL_RWops* rw=SDL_RWFromFile(path.c_str(),"rb");
        if(!rw){std::cerr<<"Atlas open failed: "<<path<<" : "<<SDL_GetError()<<'\n';return false;}
        const Sint64 size=SDL_RWsize(rw);
        if(size<=0||size>32*1024*1024){SDL_RWclose(rw);return false;}
        std::vector<unsigned char> bytes(static_cast<size_t>(size));
        const size_t got=SDL_RWread(rw,bytes.data(),1,bytes.size());SDL_RWclose(rw);
        if(got!=bytes.size())return false;
        int channels=0;
        unsigned char* pixels=stbi_load_from_memory(bytes.data(),static_cast<int>(bytes.size()),&width,&height,&channels,4);
        if(!pixels||width<=0||height<=0){std::cerr<<"Atlas decode failed: "<<path<<" : "<<(stbi_failure_reason()?stbi_failure_reason():"unknown")<<'\n';if(pixels)stbi_image_free(pixels);return false;}
        id=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,width,height);
        if(!id){stbi_image_free(pixels);return false;}
        const int result=SDL_UpdateTexture(id,nullptr,pixels,width*4);stbi_image_free(pixels);
        if(result!=0){SDL_DestroyTexture(id);id=nullptr;return false;}
        SDL_SetTextureBlendMode(id,SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(id,SDL_ScaleModeNearest);
        return true;
    }
    void release(){if(id)SDL_DestroyTexture(id);id=nullptr;width=height=0;}
};

class Renderer {
public:
    int width=1280,height=720;
    SDL_Renderer* native=nullptr;
    Atlas sprites,ground,extra,walk;
    Vec2 camera{};
    static Uint8 ch(float v){return static_cast<Uint8>(clampf(v,0,1)*255.0f+.5f);}
    void setColor(Color c){SDL_SetRenderDrawColor(native,ch(c.r),ch(c.g),ch(c.b),ch(c.a));}
    void resize(int w,int h){width=std::max(1,w);height=std::max(1,h);}
    void begin(){SDL_SetRenderDrawBlendMode(native,SDL_BLENDMODE_BLEND);setColor({.055f,.085f,.085f,1});SDL_RenderClear(native);}
    void end(){SDL_RenderPresent(native);}
    void rect(float x,float y,float w,float h,Color c){
        if(!native||w<=0||h<=0)return;setColor(c);
        SDL_Rect r{static_cast<int>(std::lround(x)),static_cast<int>(std::lround(y)),std::max(1,static_cast<int>(std::lround(w))),std::max(1,static_cast<int>(std::lround(h)))};
        SDL_RenderFillRect(native,&r);
    }
    void outline(float x,float y,float w,float h,Color c,float t=1){rect(x,y,w,t,c);rect(x,y+h-t,w,t,c);rect(x,y,t,h,c);rect(x+w-t,y,t,h,c);}
    void circle(float x,float y,float r,Color c,bool filled=true){
        if(!native||r<=0)return;setColor(c);int radius=std::max(1,static_cast<int>(std::ceil(r)));
        if(filled){for(int dy=-radius;dy<=radius;dy++){float q=r*r-static_cast<float>(dy*dy);if(q<0)continue;int dx=static_cast<int>(std::sqrt(q));SDL_RenderDrawLine(native,static_cast<int>(std::lround(x))-dx,static_cast<int>(std::lround(y))+dy,static_cast<int>(std::lround(x))+dx,static_cast<int>(std::lround(y))+dy);}}
        else{float px=x+r,py=y;for(int i=1;i<=48;i++){float a=TAU*i/48.0f,nx=x+std::cos(a)*r,ny=y+std::sin(a)*r;SDL_RenderDrawLine(native,static_cast<int>(std::lround(px)),static_cast<int>(std::lround(py)),static_cast<int>(std::lround(nx)),static_cast<int>(std::lround(ny)));px=nx;py=ny;}}
    }
    void line(float x1,float y1,float x2,float y2,Color c,float thick=2){
        if(!native)return;setColor(c);float dx=x2-x1,dy=y2-y1,len=std::max(.001f,std::sqrt(dx*dx+dy*dy)),nx=-dy/len,ny=dx/len;
        int n=std::max(1,static_cast<int>(std::ceil(thick)));for(int i=0;i<n;i++){float o=i-(n-1)*.5f;SDL_RenderDrawLine(native,static_cast<int>(std::lround(x1+nx*o)),static_cast<int>(std::lround(y1+ny*o)),static_cast<int>(std::lround(x2+nx*o)),static_cast<int>(std::lround(y2+ny*o)));}
    }
    void sprite(const Sprite& s,float x,float y,float w,float h,float angle=0,float alpha=1){
        const Atlas& a=s.atlas==1?extra:(s.atlas==2?walk:sprites);
        if(!native||!a.id||a.width<=0||a.height<=0||w<=0||h<=0)return;
        // Sprite tables stay in original source-pixel coordinates. The Android-ready
        // atlas package is half resolution, so convert only when sampling the image.
        constexpr float SOURCE_SCALE=0.5f;
        const int sx=static_cast<int>(std::floor(s.x*SOURCE_SCALE));
        const int sy=static_cast<int>(std::floor(s.y*SOURCE_SCALE));
        const int ex=static_cast<int>(std::lround((s.x+s.w)*SOURCE_SCALE));
        const int ey=static_cast<int>(std::lround((s.y+s.h)*SOURCE_SCALE));
        SDL_Rect src{sx,sy,std::max(1,ex-sx),std::max(1,ey-sy)};
        SDL_Rect dst{static_cast<int>(std::lround(x-w*.5f)),static_cast<int>(std::lround(y-h*.5f)),std::max(1,static_cast<int>(std::lround(w))),std::max(1,static_cast<int>(std::lround(h)))};
        SDL_SetTextureAlphaMod(a.id,ch(alpha));
        SDL_RenderCopyEx(native,a.id,&src,&dst,static_cast<double>(angle*180.0f/PI),nullptr,SDL_FLIP_NONE);
        SDL_SetTextureAlphaMod(a.id,255);
    }
    void worldSprite(const Sprite& s,Vec2 p,float w,float h,float a=0,float alpha=1){sprite(s,p.x-camera.x+width/2.0f,p.y-camera.y+height/2.0f,w,h,a,alpha);}
    void worldRect(float x,float y,float w,float h,Color c){rect(x-camera.x+width/2.0f,y-camera.y+height/2.0f,w,h,c);}
    void worldCircle(Vec2 p,float r,Color c,bool filled=true){circle(p.x-camera.x+width/2.0f,p.y-camera.y+height/2.0f,r,c,filled);}
    void worldLine(Vec2 a,Vec2 b,Color c,float t=2){line(a.x-camera.x+width/2.0f,a.y-camera.y+height/2.0f,b.x-camera.x+width/2.0f,b.y-camera.y+height/2.0f,c,t);}
    bool hasSpriteAtlas()const{return sprites.id!=nullptr;}
    bool hasExtraAtlas()const{return extra.id!=nullptr;}
    bool hasWalkAtlas()const{return walk.id!=nullptr;}
    bool hasGroundAtlas()const{return ground.id!=nullptr;}
    void tile(int sx,float x,float y,float w,float h){
        const float x0=x-camera.x+width/2.0f,y0=y-camera.y+height/2.0f;
        if(!ground.id){Color c=sx==0?Color{.19f,.22f,.22f,1}:(sx==256?Color{.43f,.44f,.39f,1}:(sx==512?Color{.33f,.25f,.22f,1}:Color{.20f,.31f,.20f,1}));rect(x0,y0,w,h,c);return;}
        const int tw=std::max(1,static_cast<int>(std::ceil(w))),th=std::max(1,static_cast<int>(std::ceil(h)));
        for(int oy=0;oy<th;oy+=256)for(int ox=0;ox<tw;ox+=256){const int sw=std::min(256,tw-ox),sh=std::min(256,th-oy);SDL_Rect src{sx/2,0,std::max(1,sw/2),std::max(1,sh/2)},dst{static_cast<int>(std::lround(x0))+ox,static_cast<int>(std::lround(y0))+oy,sw,sh};SDL_RenderCopy(native,ground.id,&src,&dst);}
    }
    void text(float x,float y,const std::string& str,Color c,float scale=1){
        float cursor=x;for(char raw:str){char ch=raw;if(ch>='a'&&ch<='z')ch=static_cast<char>(ch-'a'+'A');const auto rows=glyph(ch);
            for(int row=0;row<7;row++)for(int col=0;col<5;col++)if(rows[row]&(1u<<(4-col)))rect(cursor+col*scale,y+row*scale,scale,scale,c);
            cursor+=6*scale;}
    }
private:
    static std::array<unsigned char,7> glyph(char c) {
#define G(a,b,c,d,e,f,g) return {{a,b,c,d,e,f,g}}
        switch(c){
        case 'A':G(14,17,17,31,17,17,17);case 'B':G(30,17,17,30,17,17,30);case 'C':G(14,17,16,16,16,17,14);
        case 'D':G(30,17,17,17,17,17,30);case 'E':G(31,16,16,30,16,16,31);case 'F':G(31,16,16,30,16,16,16);
        case 'G':G(14,17,16,23,17,17,15);case 'H':G(17,17,17,31,17,17,17);case 'I':G(31,4,4,4,4,4,31);
        case 'J':G(7,2,2,2,18,18,12);case 'K':G(17,18,20,24,20,18,17);case 'L':G(16,16,16,16,16,16,31);
        case 'M':G(17,27,21,21,17,17,17);case 'N':G(17,25,25,21,19,19,17);case 'O':G(14,17,17,17,17,17,14);
        case 'P':G(30,17,17,30,16,16,16);case 'Q':G(14,17,17,17,21,18,13);case 'R':G(30,17,17,30,20,18,17);
        case 'S':G(15,16,16,14,1,1,30);case 'T':G(31,4,4,4,4,4,4);case 'U':G(17,17,17,17,17,17,14);
        case 'V':G(17,17,17,17,17,10,4);case 'W':G(17,17,17,21,21,21,10);case 'X':G(17,17,10,4,10,17,17);
        case 'Y':G(17,17,10,4,4,4,4);case 'Z':G(31,1,2,4,8,16,31);
        case '0':G(14,17,19,21,25,17,14);case '1':G(4,12,4,4,4,4,14);case '2':G(14,17,1,2,4,8,31);
        case '3':G(30,1,1,14,1,1,30);case '4':G(2,6,10,18,31,2,2);case '5':G(31,16,16,30,1,1,30);
        case '6':G(14,16,16,30,17,17,14);case '7':G(31,1,2,4,8,8,8);case '8':G(14,17,17,14,17,17,14);
        case '9':G(14,17,17,15,1,1,14);case '$':G(4,15,20,14,5,30,4);case ':':G(0,4,4,0,4,4,0);
        case '.':G(0,0,0,0,0,12,12);case ',':G(0,0,0,0,4,4,8);case '-':G(0,0,0,31,0,0,0);
        case '+':G(0,4,4,31,4,4,0);case '/':G(1,2,2,4,8,8,16);case '!':G(4,4,4,4,4,0,4);
        case '?':G(14,17,1,2,4,0,4);case '[':G(14,8,8,8,8,8,14);case ']':G(14,2,2,2,2,2,14);
        case '%':G(17,2,4,8,16,17,0);case '_':G(0,0,0,0,0,0,31);case '#':G(10,31,10,10,31,10,0);
        case ' ':default:G(0,0,0,0,0,0,0);
        }
#undef G
    }
};

struct Building {Vec2 p;float w=180,h=180;int sprite=0;bool collision=true;std::string label;};
struct Prop {Vec2 p;int kind=0;float scale=1;};
struct Vehicle {Vec2 p,velocity;float angle=0,speed=0,health=100;int sprite=0;bool playerOwned=false,controlled=false,police=false,tank=false,aircraft=false,destroyed=false;float altitude=0;bool airborne=false;};
struct Npc {Vec2 p,velocity,target;float hp=60,speed=35,angle=0,anim=0,fireTimer=0;int type=0,territory=-1;bool alive=true,baseGuard=false;};
struct Bullet {Vec2 p,velocity;float damage=20,life=1.6f;bool fromPlayer=true,explosive=false;};
struct Territory {std::string name;Vec2 p;float radius=120,progress=0;int reward=850;bool captured=false;};
struct Weapon {std::string name;int clip=12,ammo=12,reserve=72,damage=32;float rate=.28f,speed=670,spread=.04f,reload=1.05f;int pellets=1,price=0;bool explosive=false,owned=true;Sprite sprite;};
struct Player {Vec2 p{-72,28};float angle=0,health=100,cash=2500,wanted=0,shootTimer=0,reloadTimer=0,walk=0,invulnerable=0;int car=-1,weapon=0;bool reloading=false,dead=false;};
} // namespace bc
