    }
    void spawnNPCs() {
        npcs.clear();
        for(int i=0;i<65;i++){
            Npc n;n.p={random(-WORLD_LIMIT*.8f,WORLD_LIMIT*.8f),random(-WORLD_LIMIT*.8f,WORLD_LIMIT*.8f)};
            n.target={n.p.x+random(-120,120),n.p.y+random(-120,120)};n.type=0;n.hp=50;n.speed=random(22,42);npcs.push_back(n);
        }
        for(int z=0;z<static_cast<int>(zones.size());z++)for(int i=0;i<5;i++){
            float a=static_cast<float>(i)*TAU/5+random(-.3f,.3f),r=random(45,85);Npc n;
            n.p={zones[z].p.x+std::cos(a)*r,zones[z].p.y+std::sin(a)*r};n.target=zones[z].p;n.type=1;n.hp=70;n.speed=random(42,54);n.territory=z;n.fireTimer=random(.3f,1.3f);npcs.push_back(n);
        }
        const Vec2 hq{-CELL*.5f,-CELL*.5f};for(int i=0;i<3;i++){Npc n;n.p={hq.x+random(-110,110),hq.y+random(100,150)};n.target=hq;n.type=2;n.hp=100;n.speed=55;n.baseGuard=true;npcs.push_back(n);}
    }
    bool blocked(Vec2 p,float radius) const {
        for(const auto& b:buildings)if(b.collision&&bc_circle_aabb(p.x,p.y,radius,b.p.x-b.w*.33f,b.p.y-b.h*.30f,b.p.x+b.w*.33f,b.p.y+b.h*.33f))return true;
        return false;
    }
    void handleEvent(const SDL_Event& e) {
        if(e.type==SDL_WINDOWEVENT&&e.window.event==SDL_WINDOWEVENT_SIZE_CHANGED){
            int w=0,h=0;SDL_GetRendererOutputSize(renderer.native,&w,&h);
            renderer.resize(w>0?w:e.window.data1,h>0?h:e.window.data2);
        }
        if(e.type==SDL_KEYDOWN&&!e.key.repeat){SDL_Keycode k=e.key.keysym.sym;
            if(k==SDLK_ESCAPE){if(screen==Screen::Playing)screen=Screen::Paused;else if(screen==Screen::Paused)screen=Screen::Playing;else if(screen==Screen::Map||screen==Screen::Shop)screen=Screen::Playing;}
            if(screen==Screen::Playing){if(k==SDLK_e)enterVehicle();if(k==SDLK_r)reload();if(k==SDLK_m)screen=Screen::Map;if(k==SDLK_b)screen=Screen::Shop;if(k==SDLK_q)cycleWeapon();if(k==SDLK_SPACE)player.invulnerable=.28f;
                if(k>=SDLK_1&&k<=SDLK_4){int id=static_cast<int>(k-SDLK_1);if(weapons[id].owned)player.weapon=id;}if(k==SDLK_d)startDelivery();}
            if(k==SDLK_RETURN&&screen==Screen::Menu)startGame();
        }
        if(!touchMode&&e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){mouseDown=true;pointer(e.button.x,e.button.y,true);}
        if(e.type==SDL_MOUSEBUTTONUP&&e.button.button==SDL_BUTTON_LEFT){mouseDown=false;if(!touchMode)fireHeld=false;}
        if(!touchMode&&e.type==SDL_MOUSEMOTION){lastPointerX=e.motion.x;lastPointerY=e.motion.y;}
        if(e.type==SDL_FINGERDOWN||e.type==SDL_FINGERMOTION||e.type==SDL_FINGERUP){
            touchMode=true;handleTouch(e.type,e.tfinger);
        }
    }
    bool nearTouch(int x,int y,int cx,int cy,int radius=40) const {
        const int dx=x-cx,dy=y-cy;return dx*dx+dy*dy<=radius*radius;
    }
    void updateTouchJoystick(int x,int y) {
        const float dx=static_cast<float>(x)-joystickCenter.x,dy=static_cast<float>(y)-joystickCenter.y;
        const float len=std::sqrt(dx*dx+dy*dy),radius=62.0f,scale=len>radius?radius/len:1.0f;
        moveInput={clampf(dx*scale/radius,-1,1),clampf(dy*scale/radius,-1,1)};
        if(std::hypot(moveInput.x,moveInput.y)<.13f)moveInput={};
        moveHeld=true;
    }
    void handleTouch(Uint32 eventType,const SDL_TouchFingerEvent& finger) {
        const int x=static_cast<int>(finger.x*renderer.width),y=static_cast<int>(finger.y*renderer.height);
        const int w=renderer.width,h=renderer.height;
        if(eventType==SDL_FINGERDOWN){
            if(screen!=Screen::Playing){pointer(x,y,true);return;}
            // Floating left joystick; separate finger tracking allows simultaneous movement and fire.
            if(x<w*.47f&&y>h*.40f&&joystickFinger<0){
                joystickFinger=finger.fingerId;joystickActive=true;joystickCenter={static_cast<float>(x),static_cast<float>(y)};
                updateTouchJoystick(x,y);return;
            }
            if(nearTouch(x,y,w-78,h-94,42)){fireFinger=finger.fingerId;fireHeld=true;return;}
            if(nearTouch(x,y,w-166,h-94,39)){enterVehicle();return;}
            if(nearTouch(x,y,w-78,h-178,37)){reload();return;}
            if(nearTouch(x,y,w-166,h-178,37)){cycleWeapon();return;}
            if(nearTouch(x,y,w-254,h-94,37)){player.invulnerable=.28f;return;}
            if(nearTouch(x,y,w-78,h-250,35)){screen=Screen::Map;return;}
            if(nearTouch(x,y,w-166,h-250,35)){screen=Screen::Shop;return;}
            if(nearTouch(x,y,w-254,h-250,35)){screen=Screen::Paused;return;}
            if(hit(x,y,w/2-95,h-178,190,26)){startDelivery();return;}
            touchAim={cameraX+x-w/2.0f,cameraY+y-h/2.0f};touchAimValid=true;
            player.angle=angleTo(player.car>=0?cars[static_cast<size_t>(player.car)].p:player.p,touchAim);
        } else if(eventType==SDL_FINGERMOTION){
            if(finger.fingerId==joystickFinger)updateTouchJoystick(x,y);
        } else if(eventType==SDL_FINGERUP){
            if(finger.fingerId==joystickFinger){joystickFinger=-1;joystickActive=false;moveInput={};moveHeld=false;}
            if(finger.fingerId==fireFinger){fireFinger=-1;fireHeld=false;}
        }
    }
    void pointer(int x,int y,bool down) {
        lastPointerX=x;lastPointerY=y;if(!down)return;
        if(screen==Screen::Menu){if(hit(x,y,renderer.width/2-150,renderer.height/2+112,300,48))startGame();return;}
        if(screen==Screen::Paused){if(hit(x,y,renderer.width/2-110,renderer.height/2+35,220,44))screen=Screen::Playing;else if(hit(x,y,renderer.width/2-110,renderer.height/2+90,220,40))restart();return;}
        if(screen==Screen::GameOver){if(hit(x,y,renderer.width/2-120,renderer.height/2+40,240,46))restart();return;}
        if(screen==Screen::Map){if(hit(x,y,renderer.width-88,18,70,32)){screen=Screen::Playing;return;}if(hit(x,y,60,70,renderer.width-120,renderer.height-140)){float sc=std::min((renderer.width-180)/(WORLD_LIMIT*2),(renderer.height-200)/(WORLD_LIMIT*2));gps={(x-renderer.width/2)/sc,(y-renderer.height/2)/sc};hasGps=true;gpsLabel="CUSTOM GPS WAYPOINT";notice("GPS DESTINATION SET");screen=Screen::Playing;}return;}
        if(screen==Screen::Shop){if(hit(x,y,renderer.width-88,18,70,32)){screen=Screen::Playing;return;}for(int i=4;i<7;i++){int by=renderer.height/2-65+(i-4)*78;if(hit(x,y,renderer.width/2-165,by,330,56))buyWeapon(i);}return;}
        if(hit(x,y,renderer.width-190,160,175,26)){screen=Screen::Map;return;}
        if(hit(x,y,renderer.width-190,190,175,26)){screen=Screen::Shop;return;}
        if(hit(x,y,renderer.width/2-95,renderer.height-178,190,26)){startDelivery();return;}
        if(screen==Screen::Playing)fireHeld=true;
    }
    bool hit(int x,int y,int rx,int ry,int rw,int rh) const {return x>=rx&&y>=ry&&x<=rx+rw&&y<=ry+rh;}
    void startGame(){if(screen==Screen::Menu){screen=Screen::Playing;notice("WELCOME TO BOMBO CITY");}}
    void startDelivery(){if(player.car<0){notice("ENTER A WORKING ROAD CAR FIRST");return;}Vehicle& c=cars[static_cast<size_t>(player.car)];if(c.tank||c.aircraft||c.destroyed){notice("THIS VEHICLE CANNOT BE DELIVERED");return;}delivery=true;deliveryTarget={5*CELL,-2*CELL};deliveryReward=900;hasGps=true;gps=deliveryTarget;gpsLabel="CAR DELIVERY";notice("DELIVERY STARTED - FOLLOW GPS");}
    void enterVehicle(){if(player.car>=0){Vehicle& v=cars[static_cast<size_t>(player.car)];if(v.aircraft&&v.airborne){notice("LAND BEFORE EXITING AIRCRAFT");return;}player.p={v.p.x+std::cos(v.angle+PI/2)*42,v.p.y+std::sin(v.angle+PI/2)*42};v.controlled=false;v.playerOwned=false;player.car=-1;notice("EXITED VEHICLE");return;}
        int best=-1;float d=90;for(int i=0;i<static_cast<int>(cars.size());i++){auto& v=cars[static_cast<size_t>(i)];if(v.destroyed)continue;if(v.aircraft&&v.airborne)continue;float n=distance(player.p,v.p);if(n<d){d=n;best=i;}}
        if(best>=0){player.car=best;cars[static_cast<size_t>(best)].controlled=true;notice("VEHICLE ENTERED");}else notice("NO VEHICLE NEARBY");}
    void cycleWeapon(){for(int n=1;n<=4;n++){int id=(player.weapon+n)%4;if(weapons[id].owned){player.weapon=id;return;}}}
    void reload(){Weapon& w=weapons[static_cast<size_t>(player.weapon)];if(player.reloading||w.ammo>=w.clip||w.reserve<=0)return;player.reloading=true;player.reloadTimer=w.reload;notice("RELOADING");}
    void finishReload(){Weapon& w=weapons[static_cast<size_t>(player.weapon)];int take=std::min(w.clip-w.ammo,w.reserve);w.ammo+=take;w.reserve-=take;player.reloading=false;}
    void buyWeapon(int id){Weapon& w=weapons[static_cast<size_t>(id)];if(w.owned){notice("WEAPON ALREADY UNLOCKED");return;}if(player.cash<w.price){notice("NOT ENOUGH CASH");return;}player.cash-=w.price;w.owned=true;w.ammo=w.clip;w.reserve=w.clip*3;player.weapon=id;notice("WEAPON PURCHASED");}
    void firePlayer() {
        Weapon& w=weapons[static_cast<size_t>(player.weapon)];if(player.reloading||player.shootTimer>0)return;
        if(w.ammo<=0){notice("MAGAZINE EMPTY - RELOAD");return;}w.ammo--;player.shootTimer=w.rate;
        const Vec2 origin=player.car>=0?cars[static_cast<size_t>(player.car)].p:player.p;
        float base=player.angle;for(int i=0;i<w.pellets;i++){float a=base+random(-w.spread,w.spread);Bullet b;b.p=origin+fromAngle(a)*24;b.velocity=fromAngle(a)*w.speed;b.damage=static_cast<float>(w.damage);b.explosive=w.explosive;bullets.push_back(b);}
        player.wanted=std::min(5.0f,player.wanted+.08f);if(player.wanted>=1)spawnPolice();
    }
    void spawnPolice(){int wanted=std::max(1,static_cast<int>(std::ceil(player.wanted)));int count=0;for(auto& n:npcs)if(n.type==2&&!n.baseGuard)count++;int target=std::min(7,1+wanted*2);
        while(count<target){float a=random(0,TAU),r=random(380,540);Npc n;n.p=player.p+fromAngle(a)*r;n.target=player.p;n.type=2;n.hp=120;n.speed=random(76,94);n.fireTimer=random(1,2);npcs.push_back(n);count++;}}
    void update(float dt) {
        if(screen!=Screen::Playing)return;
        const Uint8* keys=SDL_GetKeyboardState(nullptr);Vec2 dir=moveInput;
        if(keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP])dir.y-=1;
        if(keys[SDL_SCANCODE_S]||keys[SDL_SCANCODE_DOWN])dir.y+=1;
        if(keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT])dir.x-=1;
        if(keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT])dir.x+=1;
        dir=normalized(dir);
        const int mx=lastPointerX,my=lastPointerY;
        Vec2 aim{cameraX+mx-renderer.width/2.0f,cameraY+my-renderer.height/2.0f};
        if(touchMode){
            if(touchAimValid)player.angle=angleTo(player.car>=0?cars[static_cast<size_t>(player.car)].p:player.p,touchAim);
            if(fireHeld){
                // Phone aiming: softly auto-track the nearest hostile in front of the player.
                float best=760.0f;Npc* target=nullptr;
                for(auto& n:npcs)if(n.alive&&(n.type==1||n.type==2)){
                    float d=distance(n.p,player.p);if(d<best){best=d;target=&n;}
                }
                if(target)player.angle=angleTo(player.car>=0?cars[static_cast<size_t>(player.car)].p:player.p,target->p);
            }
        } else if(mouseDown||mx!=0||my!=0)player.angle=angleTo(player.car>=0?cars[static_cast<size_t>(player.car)].p:player.p,aim);
        player.shootTimer=std::max(0.0f,player.shootTimer-dt);player.invulnerable=std::max(0.0f,player.invulnerable-dt);
        if(player.reloading){player.reloadTimer-=dt;if(player.reloadTimer<=0)finishReload();}
        if(fireHeld||mouseDown)firePlayer();

