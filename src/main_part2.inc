        glDisable(GL_TEXTURE_2D); glColor4f(c.r,c.g,c.b,c.a); glLineWidth(thick); glBegin(GL_LINES); glVertex2f(x1,y1); glVertex2f(x2,y2); glEnd(); glEnable(GL_TEXTURE_2D);
    }
    void sprite(const Sprite& s,float x,float y,float w,float h,float angle=0,float alpha=1) {
        const Atlas& a = s.atlas==1?extra:(s.atlas==2?walk:sprites);
        if(!a.id || a.width<=0 || a.height<=0) return;
        const float sourceScale=s.atlas==1?0.5f:0.25f;
        const float u0=(s.x*sourceScale)/a.width,u1=((s.x+s.w)*sourceScale)/a.width;
        const float v0=(s.y*sourceScale)/a.height,v1=((s.y+s.h)*sourceScale)/a.height;
        glBindTexture(GL_TEXTURE_2D,a.id); glColor4f(1,1,1,alpha);
        glPushMatrix(); glTranslatef(x,y,0); if(std::abs(angle)>0.0001f) glRotatef(angle*180.0f/PI,0,0,1);
        glBegin(GL_QUADS);
        glTexCoord2f(u0,v0); glVertex2f(-w/2,-h/2);
        glTexCoord2f(u1,v0); glVertex2f(w/2,-h/2);
        glTexCoord2f(u1,v1); glVertex2f(w/2,h/2);
        glTexCoord2f(u0,v1); glVertex2f(-w/2,h/2);
        glEnd(); glPopMatrix(); glColor4f(1,1,1,1);
    }
    void worldSprite(const Sprite& s,Vec2 p,float w,float h,float angle=0,float alpha=1) {
        sprite(s,p.x-camera.x+width/2.0f,p.y-camera.y+height/2.0f,w,h,angle,alpha);
    }
    void worldRect(float x,float y,float w,float h,Color c) { rect(x-camera.x+width/2.0f,y-camera.y+height/2.0f,w,h,c); }
    void worldCircle(Vec2 p,float r,Color c,bool filled=true) { circle(p.x-camera.x+width/2.0f,p.y-camera.y+height/2.0f,r,c,filled); }
    void worldLine(Vec2 a,Vec2 b,Color c,float thick=2) { line(a.x-camera.x+width/2.0f,a.y-camera.y+height/2.0f,b.x-camera.x+width/2.0f,b.y-camera.y+height/2.0f,c,thick); }
    bool hasSpriteAtlas() const { return sprites.id!=0; }
    bool hasExtraAtlas() const { return extra.id!=0; }
    bool hasWalkAtlas() const { return walk.id!=0; }
    bool hasGroundAtlas() const { return ground.id!=0; }
    void tile(int sx,float x,float y,float w,float h) {
        Sprite s{static_cast<float>(sx),0,256,256,0};
        const float x0=x-camera.x+width/2.0f,y0=y-camera.y+height/2.0f;
        if(!ground.id) {
            const Color fallback = sx==0?Color{.19f,.22f,.22f,1}:(sx==256?Color{.43f,.44f,.39f,1}:(sx==512?Color{.33f,.25f,.22f,1}:Color{.20f,.31f,.20f,1}));
            rect(x0,y0,w,h,fallback); return;
        }
        glBindTexture(GL_TEXTURE_2D,ground.id); glColor4f(1,1,1,1);
        const float u0=(s.x*.5f)/ground.width,u1=(s.x*.5f+128.0f)/ground.width,v0=0,v1=1;
        glBegin(GL_QUADS); glTexCoord2f(u0,v0);glVertex2f(x0,y0);glTexCoord2f(u1,v0);glVertex2f(x0+w,y0);
        glTexCoord2f(u1,v1);glVertex2f(x0+w,y0+h);glTexCoord2f(u0,v1);glVertex2f(x0,y0+h);glEnd();
    }
    void text(float x,float y,const std::string& str,Color c,float scale=1) {
        glDisable(GL_TEXTURE_2D); glColor4f(c.r,c.g,c.b,c.a);
        float cursor=x;
        for(char raw:str){char ch=raw;if(ch>='a'&&ch<='z')ch=static_cast<char>(ch-'a'+'A');
            const auto rows=glyph(ch); for(int row=0;row<7;row++)for(int col=0;col<5;col++)if(rows[row]&(1u<<(4-col))){float px=cursor+col*scale,py=y+row*scale;glBegin(GL_QUADS);glVertex2f(px,py);glVertex2f(px+scale,py);glVertex2f(px+scale,py+scale);glVertex2f(px,py+scale);glEnd();}
            cursor+=6*scale;
        } glEnable(GL_TEXTURE_2D);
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

struct Building { Vec2 p; float w=180,h=180; int sprite=0; bool collision=true; std::string label; };
struct Prop { Vec2 p; int kind=0; float scale=1; };
struct Vehicle { Vec2 p,velocity; float angle=0,speed=0,health=100; int sprite=0; bool playerOwned=false,controlled=false,police=false,tank=false,aircraft=false,destroyed=false; float altitude=0; bool airborne=false; };
struct Npc { Vec2 p,velocity,target; float hp=60,speed=35,angle=0,anim=0,fireTimer=0; int type=0,territory=-1; bool alive=true,baseGuard=false; };
struct Bullet { Vec2 p,velocity; float damage=20,life=1.6f; bool fromPlayer=true,explosive=false; };
struct Territory { std::string name; Vec2 p; float radius=120,progress=0; int reward=850; bool captured=false; };
struct Weapon { std::string name; int clip=12,ammo=12,reserve=72,damage=32; float rate=.28f,speed=670,spread=.04f,reload=1.05f; int pellets=1,price=0; bool explosive=false,owned=true; Sprite sprite; };
struct Player { Vec2 p{-72,28}; float angle=0,health=100,cash=2500,wanted=0,shootTimer=0,reloadTimer=0,walk=0,invulnerable=0; int car=-1,weapon=0; bool reloading=false,dead=false; };
