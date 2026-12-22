        for(auto&b:bullets)renderer.worldRect(b.p.x-3,b.p.y-3,6,6,b.fromPlayer?Color{1,.82f,.35f,1}:Color{1,.25f,.23f,1});
        if(hasGps){float x=player.p.x,y=player.p.y;renderer.line(x-cameraX+renderer.width/2,y-cameraY+renderer.height/2,gps.x-cameraX+renderer.width/2,gps.y-cameraY+renderer.height/2,{1,.8f,.3f,.85f},2);renderer.circle(gps.x-cameraX+renderer.width/2,gps.y-cameraY+renderer.height/2,9,{1,.8f,.3f,1},false);}
    }
    void drawBuilding(const Building& b){
        const Sprite s=buildingSprite(b.sprite);
        const float w=b.w,h=b.h;
        const bool ready=s.atlas==1?renderer.hasExtraAtlas():renderer.hasSpriteAtlas();
        // Offset shadow makes the flat 2D art read as elevated city blocks.
        renderer.worldRect(b.p.x-w*.43f+11,b.p.y-h*.34f+17,w*.86f,h*.72f,{.015f,.025f,.025f,.42f});
        if(ready)renderer.worldSprite(s,b.p,w,h,0,1);
        else{
            Color c=b.sprite==2?Color{.37f,.32f,.27f,1}:(b.sprite==1?Color{.48f,.43f,.34f,1}:(b.sprite>=3?Color{.36f,.43f,.40f,1}:Color{.39f,.42f,.39f,1}));
            renderer.worldRect(b.p.x-w*.39f,b.p.y-h*.25f,w*.78f,h*.62f,c);
            renderer.worldRect(b.p.x-w*.33f,b.p.y-h*.36f,w*.66f,h*.16f,{.20f,.24f,.23f,1});
            renderer.worldRect(b.p.x-w*.27f,b.p.y-h*.07f,12,18,{.77f,.68f,.40f,1});
            renderer.worldRect(b.p.x+12,b.p.y-h*.07f,12,18,{.77f,.68f,.40f,1});
        }
        // Roof highlight and shopfront windows add depth without 3D geometry.
        renderer.worldRect(b.p.x-w*.37f,b.p.y-h*.34f,w*.74f,3,{.82f,.78f,.64f,.22f});
        if(b.sprite==0||b.sprite==5||b.sprite==6){
            renderer.worldRect(b.p.x-w*.24f,b.p.y+h*.20f,w*.48f,7,{.08f,.16f,.16f,.82f});
            renderer.worldRect(b.p.x-w*.20f,b.p.y+h*.205f,w*.40f,2,{.55f,.82f,.72f,.45f});
        }
    }
    void drawProp(const Prop& p){
        if(p.kind==1){
            if(renderer.hasSpriteAtlas())renderer.worldSprite({1229,703,237,289,0},p.p,90*p.scale/.30f,108*p.scale/.30f,0,1);
            else{renderer.worldRect(p.p.x-5,p.p.y-20,10,36,{.28f,.20f,.12f,1});renderer.worldCircle({p.p.x,p.p.y-38},25*p.scale,{.13f,.36f,.19f,1});}
        }else if(p.kind==0){
            renderer.worldRect(p.p.x-145,p.p.y-120,290,240,{.10f,.23f,.16f,1});
            renderer.outline(p.p.x-145-renderer.camera.x+renderer.width/2,p.p.y-120-renderer.camera.y+renderer.height/2,290,240,{.49f,.58f,.40f,.8f},4);
            renderer.worldCircle(p.p,54,{.19f,.34f,.22f,1});
            renderer.worldCircle({p.p.x-45,p.p.y+35},28,{.23f,.39f,.25f,1});
            renderer.worldCircle({p.p.x+48,p.p.y-28},32,{.17f,.33f,.20f,1});
        }else if(p.kind==2){
            renderer.worldRect(p.p.x-3,p.p.y-28,6,36,{.16f,.22f,.22f,1});
            renderer.worldCircle({p.p.x,p.p.y-30},8,{.96f,.83f,.54f,.85f});
            renderer.worldCircle({p.p.x,p.p.y-30},19,{1,.86f,.57f,.08f});
        }else if(p.kind==3){
            renderer.worldRect(p.p.x-34,p.p.y-12,68,24,{.24f,.29f,.25f,1});
            renderer.outline(p.p.x-34,p.p.y-12,68,24,{.67f,.59f,.34f,1},3);
        }else if(p.kind==4){
            renderer.worldRect(p.p.x-210,p.p.y-76,420,152,{.20f,.24f,.25f,1});
            for(int k=-3;k<=3;k++)renderer.worldRect(p.p.x-198,p.p.y+k*18-2,396,4,{.82f,.82f,.72f,.75f});
        }
    }
    void drawCar(const Vehicle& c){
        if(c.destroyed){renderer.worldRect(c.p.x-20,c.p.y-18,40,36,{.13f,.14f,.14f,1});return;}
        float w=44,h=84;
        if(c.sprite==5||c.sprite==7||c.sprite==8){w=44;h=96;}
        if(c.sprite==6){w=46;h=98;}
        if(c.tank){w=68;h=126;}
        if(c.aircraft){w=c.sprite==11?154.0f:120.0f;h=c.sprite==11?148.0f:130.0f;}
        if(c.aircraft&&c.altitude>0)renderer.worldCircle(c.p,Math.max(22.0f,w*.32f),{.01f,.02f,.02f,.28f},true);
        Vec2 shown=c.p;shown.y-=c.altitude;
        // Ground shadow, then the correct cropped frame from the source atlas.
        renderer.worldCircle({c.p.x,c.p.y+10},std::max(12.0f,w*.34f),{.01f,.015f,.015f,.32f},true);
        Sprite s=carSprite(c.sprite);bool ready=s.atlas==1?renderer.hasExtraAtlas():renderer.hasSpriteAtlas();
        if(ready)renderer.worldSprite(s,shown,w,h,c.angle+PI/2,1);
        else{
            Color body=c.police?Color{.18f,.28f,.65f,1}:(c.tank?Color{.30f,.36f,.26f,1}:(c.aircraft?Color{.66f,.69f,.65f,1}:Color{.67f,.28f,.19f,1}));
            renderer.worldRect(shown.x-w*.5f,shown.y-h*.5f,w,h,body);
            renderer.worldRect(shown.x-w*.29f,shown.y-h*.26f,w*.58f,h*.36f,{.11f,.19f,.21f,1});
        }
        if(c.controlled)renderer.worldCircle(c.p,Math.max(w,h)*.60f,{.25f,1,.8f,.85f},false);
    }
    void drawNpc(const Npc& n){
        const int row=n.type==0?1:(n.type==1?2:3);
        const int frame=static_cast<int>(n.anim)%4;
        Sprite s{frame*303.5f,row*324.0f,303.5f,324.0f,2};
        if(renderer.hasWalkAtlas())renderer.worldSprite(s,n.p,34,48,n.angle+PI/2,1);
        else{
            Color c=n.type==1?Color{.77f,.20f,.16f,1}:(n.type==2?Color{.17f,.39f,.80f,1}:Color{.73f,.67f,.51f,1});
            renderer.worldCircle({n.p.x,n.p.y-11},8,c);renderer.worldRect(n.p.x-6,n.p.y-5,12,20,c);
        }
    }
    void drawPlayer(){
        const int frame=static_cast<int>(player.walk)%4;
        Sprite s{frame*303.5f,0,303.5f,324,2};
        if(renderer.hasWalkAtlas())renderer.worldSprite(s,player.p,36,52,player.angle+PI/2,1);
        else{renderer.worldCircle({player.p.x,player.p.y-12},9,{.18f,.84f,.70f,1});renderer.worldRect(player.p.x-7,player.p.y-5,14,23,{.15f,.63f,.57f,1});renderer.worldLine(player.p,player.p+fromAngle(player.angle)*23,{.95f,.84f,.58f,1},3);}
    }
    void renderMinimap(){int x=renderer.width-194,y=12,w=182,h=154;panel(x,y,w,h);renderer.text(x+9,y+8,"CITY RADAR",{.72f,.84f,.79f,1},1.25f);renderer.rect(x+8,y+27,w-16,h-44,{.08f,.14f,.14f,1});float sc=.035f,cx=x+w/2,cy=y+82;
        for(int i=-8;i<=8;i++){renderer.rect(cx+i*CELL*sc-2,y+28,4,h-48,{.22f,.30f,.28f,1});renderer.rect(x+8,cy+i*CELL*sc-2,w-16,4,{.22f,.30f,.28f,1});}
        for(auto&b:buildings)if(std::abs(b.p.x-player.p.x)<1900&&std::abs(b.p.y-player.p.y)<1900)renderer.rect(cx+(b.p.x-player.p.x)*sc-2,cy+(b.p.y-player.p.y)*sc-2,4,4,{.40f,.53f,.47f,1});
        for(auto&n:npcs)if(n.alive&&distance(n.p,player.p)<1900)renderer.rect(cx+(n.p.x-player.p.x)*sc-2,cy+(n.p.y-player.p.y)*sc-2,4,4,n.type==1?Color{1,.3f,.25f,1}:(n.type==2?Color{.3f,.8f,1,1}:Color{.7f,.8f,.72f,1}));
        renderer.circle(cx,cy,4,{.25f,.96f,.83f,1});renderer.outline(x,y,w,h,{.42f,.63f,.58f,.9f},2);renderer.text(x+8,y+h-12,"FULL MAP  M",{.35f,.88f,.80f,1},1);
    }
    void panel(float x,float y,float w,float h){renderer.rect(x,y,w,h,{.025f,.055f,.062f,.91f});renderer.outline(x,y,w,h,{.34f,.52f,.48f,.55f},2);}
    void renderHud(){
        panel(12,12,178,53);renderer.rect(20,20,34,34,{.17f,.72f,.68f,1});renderer.outline(20,20,34,34,{.55f,1,.87f,1},2);renderer.text(29,27,"B",{.03f,.10f,.11f,1},3);
        renderer.text(62,23,"BOMBO CITY",{.90f,.97f,.92f,1},1.6f);renderer.text(62,43,"PIXEL URBAN ACTION",{.48f,.68f,.65f,1},.9f);
        panel(renderer.width/2-150,12,300,53);renderer.text(renderer.width/2-135,22,"CASH",{.55f,.68f,.63f,1},1);renderer.text(renderer.width/2-135,40,"$"+std::to_string(static_cast<int>(player.cash)),{1,.79f,.34f,1},2);
        renderer.text(renderer.width/2+12,22,"WANTED",{.55f,.68f,.63f,1},1);std::string stars;int wanted=static_cast<int>(std::ceil(player.wanted));for(int i=0;i<5;i++)stars+=i<wanted?"*":"-";renderer.text(renderer.width/2+12,40,stars,{1,.34f,.30f,1},2);
        renderMinimap();panel(12,renderer.height-142,254,130);renderer.text(24,renderer.height-128,"PLAYER STATUS  ACTIVE",{.51f,.69f,.63f,1},1.2f);
        renderer.text(24,renderer.height-108,"HEALTH",{.70f,.79f,.73f,1},1);renderer.text(180,renderer.height-108,std::to_string(static_cast<int>(player.health))+" / 100",{1,1,1,1},1.2f);
        renderer.rect(24,renderer.height-96,220,9,{.10f,.17f,.16f,1});renderer.rect(25,renderer.height-95,218*clampf(player.health/100,0,1),7,{.35f,.83f,.64f,1});
        renderer.text(24,renderer.height-76,"CURRENT OBJECTIVE",{.52f,.69f,.63f,1},.9f);renderer.text(24,renderer.height-61,zones.empty()?"EXPLORE CITY":(zones[0].captured?"TAKE THE NEXT DISTRICT":"TAKE THE OLD PORT"),{1,.79f,.34f,1},1.35f);
        renderer.text(24,renderer.height-43,"CLEAR GUARDS, THEN HOLD THE ZONE",{.65f,.73f,.68f,1},.78f);renderer.text(24,renderer.height-28,"GUARDS: "+std::to_string(guardsRemaining)+" REMAINING",{.32f,.89f,.79f,1},.9f);
        panel(renderer.width-250,renderer.height-142,238,130);Weapon&w=weapons[static_cast<size_t>(player.weapon)];renderer.text(renderer.width-235,renderer.height-126,"EQUIPPED WEAPON",{.52f,.68f,.62f,1},.9f);renderer.text(renderer.width-235,renderer.height-106,w.name,{1,.86f,.60f,1},1.25f);
        renderer.sprite(w.sprite,renderer.width-188,renderer.height-68,72,30,0,1);renderer.text(renderer.width-112,renderer.height-78,std::to_string(w.ammo),{1,1,1,1},3);renderer.text(renderer.width-112,renderer.height-53,"/ "+std::to_string(w.reserve),{.57f,.69f,.65f,1},1.3f);
        for(int i=0;i<4;i++){int bx=renderer.width-238+i*55;renderer.rect(bx,renderer.height-29,51,18,player.weapon==i?Color{.95f,.73f,.32f,1}:Color{.10f,.17f,.16f,1});renderer.text(bx+7,renderer.height-25,std::to_string(i+1)+(i==0?" P":(i==1?" S":(i==2?" G":" R"))),player.weapon==i?Color{.15f,.12f,.06f,1}:Color{.70f,.79f,.73f,1},.85f);}
        renderer.rect(renderer.width-190,174,175,25,{.04f,.13f,.13f,.9f});renderer.text(renderer.width-182,182,"MAP  [M]",{.35f,.90f,.80f,1},1);
        renderer.rect(renderer.width-190,202,175,25,{.04f,.13f,.13f,.9f});renderer.text(renderer.width-182,210,"GUN RUNNER  [B]",{1,.79f,.38f,1},1);
        renderer.rect(renderer.width/2-95,renderer.height-178,190,26,{.04f,.14f,.13f,.92f});renderer.text(renderer.width/2-84,renderer.height-170,delivery?"CANCEL DELIVERY":"CAR DELIVERY  +$900",{.52f,.94f,.79f,1},.9f);
        if(!touchMode)renderer.text(renderer.width/2-230,renderer.height-14,"WASD MOVE  MOUSE AIM/FIRE  E CAR  R RELOAD  SPACE JUMP  ESC PAUSE",{.77f,.84f,.79f,.8f},.85f);
        if(touchMode)renderTouchControls();
        if(toastTime>0){renderer.rect(renderer.width/2-190,renderer.height*.20f,380,32,{.02f,.11f,.09f,.94f});renderer.outline(renderer.width/2-190,renderer.height*.20f,380,32,{.32f,.82f,.68f,1},2);renderer.text(renderer.width/2-180,renderer.height*.20f+12,toastMessage,{.90f,1,.94f,1},1);}
    }
    void touchButton(int x,int y,const char* label,bool active=false){
        renderer.circle(x,y,34,{.025f,.055f,.060f,.76f},true);
        renderer.circle(x,y,31,active?Color{.27f,.77f,.65f,.94f}:Color{.34f,.54f,.49f,.92f},false);
        renderer.text(x-14,y-4,label,{.92f,.97f,.91f,1},1.05f);
    }
    void renderTouchControls(){
        const int h=renderer.height,w=renderer.width;
        const Vec2 base=joystickActive?joystickCenter:Vec2{92.0f,h-106.0f};
        renderer.circle(base.x,base.y,67,{.06f,.12f,.13f,.45f},false);
        renderer.circle(base.x+moveInput.x*37,base.y+moveInput.y*37,25,{.40f,.76f,.68f,.75f},true);
        touchButton(w-78,h-94,"FIRE",fireHeld);
        touchButton(w-166,h-94,"CAR");
        touchButton(w-78,h-178,"RLD",player.reloading);
        touchButton(w-166,h-178,"GUN");
        touchButton(w-254,h-94,"JMP");
        touchButton(w-78,h-250,"MAP");
        touchButton(w-166,h-250,"SHOP");
        touchButton(w-254,h-250,"PAUSE");
    }
    void renderMap(){renderer.rect(0,0,renderer.width,renderer.height,{.015f,.035f,.035f,.97f});renderer.text(22,20,"BOMBO CITY / GPS MAP",{.35f,.90f,.80f,1},2);renderer.rect(renderer.width-88,18,70,32,{.18f,.37f,.32f,1});renderer.text(renderer.width-75,29,"CLOSE",{1,1,1,1},1);
        float sc=std::min((renderer.width-180)/(WORLD_LIMIT*2),(renderer.height-200)/(WORLD_LIMIT*2));float cx=renderer.width/2.0f,cy=renderer.height/2.0f;
        for(int i=-9;i<=9;i++){renderer.rect(cx+i*CELL*sc-ROAD*sc/2,65,ROAD*sc,renderer.height-130,{.20f,.28f,.26f,1});renderer.rect(90,cy+i*CELL*sc-ROAD*sc/2,renderer.width-180,ROAD*sc,{.20f,.28f,.26f,1});}
        for(auto&b:buildings)renderer.rect(cx+b.p.x*sc-b.w*sc*.32f,cy+b.p.y*sc-b.h*sc*.32f,std::max(1.0f,b.w*sc*.64f),std::max(1.0f,b.h*sc*.64f),{.39f,.53f,.47f,1});
        for(auto&z:zones){float x=cx+z.p.x*sc,y=cy+z.p.y*sc;renderer.circle(x,y,std::max(4.0f,z.radius*sc),z.captured?Color{.3f,.9f,.6f,.8f}:Color{.95f,.36f,.3f,.8f},false);}
        if(hasGps) renderer.circle(cx+gps.x*sc,cy+gps.y*sc,7,{1,.8f,.32f,1});
        renderer.circle(cx+player.p.x*sc,cy+player.p.y*sc,7,{.3f,.97f,.82f,1});
        renderer.text(20,renderer.height-28,"TAP THE MAP TO SET A GPS DESTINATION",{.65f,.77f,.71f,1},1);
    }
    void renderShop(){renderer.rect(0,0,renderer.width,renderer.height,{.01f,.025f,.025f,.96f});renderer.text(28,24,"GUN RUNNER ARMS",{1,.79f,.36f,1},2.4f);renderer.text(30,55,"CASH $"+std::to_string(static_cast<int>(player.cash)),{.60f,.85f,.74f,1},1.3f);renderer.rect(renderer.width-88,18,70,32,{.18f,.37f,.32f,1});renderer.text(renderer.width-75,29,"CLOSE",{1,1,1,1},1);
        for(int i=4;i<7;i++){int y=renderer.height/2-65+(i-4)*78;panel(renderer.width/2-165,y,330,56);renderer.text(renderer.width/2-150,y+10,weapons[i].name,{1,.87f,.65f,1},1.5f);renderer.text(renderer.width/2-150,y+32,"$"+std::to_string(weapons[i].price),{.48f,.91f,.76f,1},1.25f);renderer.text(renderer.width/2+70,y+22,weapons[i].owned?"OWNED":"BUY",{.98f,.81f,.42f,1},1.2f);}
        renderer.text(renderer.width/2-170,renderer.height-55,"EARN CASH THROUGH GANG FIGHTS, DISTRICT TAKEOVERS AND DELIVERIES",{.64f,.76f,.69f,1},.9f);
    }
    void renderOverlay(){if(screen==Screen::Menu){renderer.rect(0,0,renderer.width,renderer.height,{.01f,.04f,.05f,.86f});panel(renderer.width/2-220,renderer.height/2-170,440,350);renderer.text(renderer.width/2-190,renderer.height/2-128,"A TOP-DOWN PIXEL CRIME SANDBOX",{.34f,.91f,.82f,1},1.2f);renderer.text(renderer.width/2-190,renderer.height/2-85,"BOMBO CITY",{.95f,.82f,.48f,1},4.4f);renderer.text(renderer.width/2-190,renderer.height/2-40,"A LIVING CITY OF CARS, GANGS AND",{.72f,.82f,.76f,1},1.15f);renderer.text(renderer.width/2-190,renderer.height/2-22,"DISTRICTS. DRIVE, FIGHT AND TAKE OVER.",{.72f,.82f,.76f,1},1.15f);renderer.rect(renderer.width/2-150,renderer.height/2+112,300,48,{.95f,.77f,.37f,1});renderer.text(renderer.width/2-84,renderer.height/2+130,"START GAME",{.13f,.11f,.06f,1},1.8f);renderer.text(renderer.width/2-160,renderer.height/2+195,"WASD / ARROWS OR TOUCH JOYSTICK",{.47f,.65f,.59f,1},.9f);}
        else if(screen==Screen::Paused){renderer.rect(0,0,renderer.width,renderer.height,{.01f,.02f,.02f,.78f});panel(renderer.width/2-150,renderer.height/2-100,300,250);renderer.text(renderer.width/2-90,renderer.height/2-60,"PAUSED",{1,.8f,.4f,1},3);renderer.text(renderer.width/2-90,renderer.height/2-20,"THE CITY IS WAITING",{.7f,.82f,.75f,1},1);renderer.rect(renderer.width/2-110,renderer.height/2+35,220,44,{.28f,.82f,.70f,1});renderer.text(renderer.width/2-50,renderer.height/2+51,"RESUME",{.03f,.10f,.09f,1},1.8f);renderer.rect(renderer.width/2-110,renderer.height/2+90,220,40,{.24f,.34f,.31f,1});renderer.text(renderer.width/2-50,renderer.height/2+103,"RESTART",{1,1,1,1},1.4f);}
        else if(screen==Screen::GameOver){renderer.rect(0,0,renderer.width,renderer.height,{.02f,.01f,.01f,.9f});renderer.text(renderer.width/2-88,renderer.height/2-55,"BUSTED",{1,.31f,.28f,1},4);renderer.text(renderer.width/2-150,renderer.height/2+5,"YOU WERE TAKEN OUT. RESTART THE CITY.",{.82f,.82f,.78f,1},1.1f);renderer.rect(renderer.width/2-120,renderer.height/2+40,240,46,{.94f,.77f,.39f,1});renderer.text(renderer.width/2-72,renderer.height/2+56,"RESTART CITY",{.12f,.1f,.05f,1},1.5f);}}
    void render(){renderer.begin();renderWorld();renderHud();if(screen==Screen::Map)renderMap();else if(screen==Screen::Shop)renderShop();if(screen!=Screen::Playing)renderOverlay();renderer.end();}
};
} // namespace bc

#if defined(__ANDROID__)
extern "C" int SDL_main(int argc,char**argv){
#else
#ifdef __ANDROID__
extern "C" int SDL_main(int argc,char**argv){
#else
int main(int argc,char**argv){
#endif
#endif
    (void)argc;(void)argv;
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER|SDL_INIT_EVENTS)!=0){std::cerr<<"SDL init failed: "<<SDL_GetError()<<'\n';return 1;}
#ifdef __ANDROID__
    SDL_SetHint(SDL_HINT_RENDER_DRIVER,"opengles2");
    SDL_SetHint(SDL_HINT_ORIENTATIONS,"LandscapeLeft LandscapeRight");
#else
    SDL_SetHint(SDL_HINT_RENDER_DRIVER,"opengl");
#endif
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
    Uint32 flags=SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI;
#ifdef __ANDROID__
    flags|=SDL_WINDOW_FULLSCREEN;
#endif
    SDL_Window*window=SDL_CreateWindow("BOMBO CITY - Native 2.5D",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1280,720,flags);
    if(!window){std::cerr<<"Window creation failed: "<<SDL_GetError()<<'\n';SDL_Quit();return 1;}
    SDL_Renderer* native=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!native){std::cerr<<"Accelerated renderer unavailable, using software fallback: "<<SDL_GetError()<<'\n';native=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);}
    if(!native){std::cerr<<"Renderer creation failed: "<<SDL_GetError()<<'\n';SDL_DestroyWindow(window);SDL_Quit();return 1;}
    SDL_RendererInfo info{};if(SDL_GetRendererInfo(native,&info)==0)std::cout<<"Renderer backend: "<<info.name<<'\n';
    int w=0,h=0;SDL_GetRendererOutputSize(native,&w,&h);
    bc::Game game;game.renderer.native=native;game.renderer.resize(w,h);
#ifdef __ANDROID__
    game.touchMode=true;
    const std::string assetRoot=".";
#else
#ifdef BOMBO_ASSET_DIR
    const std::string assetRoot=BOMBO_ASSET_DIR;
#else
    const std::string assetRoot="assets";
#endif
#endif
    if(!game.init(assetRoot)){
        game.renderer.sprites.release();game.renderer.ground.release();game.renderer.extra.release();game.renderer.walk.release();
        SDL_DestroyRenderer(native);SDL_DestroyWindow(window);SDL_Quit();return 2;
    }
    bool running=true;Uint64 previous=SDL_GetPerformanceCounter();const double freq=static_cast<double>(SDL_GetPerformanceFrequency());
    while(running){
        SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)running=false;else game.handleEvent(e);}
        Uint64 now=SDL_GetPerformanceCounter();float dt=static_cast<float>((now-previous)/freq);previous=now;dt=bc::clampf(dt,0.0f,.05f);
        game.update(dt);game.render();
    }
    game.save();game.renderer.sprites.release();game.renderer.ground.release();game.renderer.extra.release();game.renderer.walk.release();
    SDL_DestroyRenderer(native);SDL_DestroyWindow(window);SDL_Quit();return 0;
}
