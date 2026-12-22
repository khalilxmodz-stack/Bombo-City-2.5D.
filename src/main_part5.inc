        if(player.car>=0)updatePlayerCar(dt,dir,keys);else updatePlayerWalk(dt,dir);
        updateTraffic(dt);updateNPCs(dt);updateBullets(dt);updateZones(dt);updateWanted(dt);updateDelivery(dt);
        cameraX+=(player.p.x-cameraX)*std::min(1.0f,dt*5.5f);cameraY+=(player.p.y-cameraY)*std::min(1.0f,dt*5.5f);
        saveTimer+=dt;if(saveTimer>8){saveTimer=0;save();}
        if(player.health<=0){player.health=0;screen=Screen::GameOver;save();}
        if(toastTime>0)toastTime-=dt;
    }
    void updatePlayerWalk(float dt,Vec2 dir){
        if(length(dir)>0.01f){Vec2 next=player.p+dir*170.0f*dt;if(!blocked({next.x,player.p.y},PLAYER_RADIUS))player.p.x=next.x;if(!blocked({player.p.x,next.y},PLAYER_RADIUS))player.p.y=next.y;player.walk+=dt*9;}
        player.p.x=clampf(player.p.x,-WORLD_LIMIT,WORLD_LIMIT);player.p.y=clampf(player.p.y,-WORLD_LIMIT,WORLD_LIMIT);
    }
    void updatePlayerCar(float dt,Vec2 dir,const Uint8* keys){Vehicle& v=cars[static_cast<size_t>(player.car)];float throttle=dir.y<-.12f?1.0f:0.0f,brake=dir.y>.12f?1.0f:0.0f;
        if(keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP]) throttle=1;
        if(keys[SDL_SCANCODE_S]||keys[SDL_SCANCODE_DOWN]) brake=1;
        float steering=dir.x;if(keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT])steering=-1;if(keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT])steering=1;
        if(v.aircraft){
            const Vec2 airport{-4*CELL+CELL*.5f,3*CELL+CELL*.5f};const Vec2 military{3*CELL+CELL*.5f,2*CELL+CELL*.5f};
            const bool runway=distance(v.p,airport)<470||distance(v.p,military)<340;
            if(!v.airborne){v.speed+=throttle*(runway?210.0f:115.0f)*dt;v.speed-=brake*300*dt;v.speed*=std::pow(.997f,dt*60);v.speed=clampf(v.speed,0,runway?245.0f:85.0f);if(runway&&v.speed>145){v.airborne=true;notice("AIRCRAFT LIFTOFF");}}
            else {v.speed+=throttle*90*dt;v.speed-=brake*100*dt;v.speed=clampf(v.speed,70,260);v.altitude=clampf(v.altitude+(throttle?38.0f:-18.0f)*dt,0,260);if(v.altitude<=0&&v.speed<95){v.airborne=false;notice("AIRCRAFT LANDED");}}
            v.angle+=steering*(v.airborne?.8f:.34f)*dt;Vec2 next=v.p+fromAngle(v.angle)*v.speed*dt;if(v.airborne||!blocked(next,22))v.p=next;else v.speed*=.35f;
        } else {
            const float accel=v.tank?125.0f:260.0f,top=v.tank?72.0f:230.0f;
            v.speed+=throttle*accel*dt;v.speed-=brake*(v.tank?170.0f:360.0f)*dt;v.speed*=std::pow(v.tank?.991f:.985f,dt*60);v.speed=clampf(v.speed,v.tank?-35.0f:-90.0f,top);
            v.angle+=steering*(v.tank?.34f:.6f)*(0.35f+std::min(1.0f,std::abs(v.speed)/100.0f))*dt*(v.speed>=0?1:-1);
            Vec2 next=v.p+fromAngle(v.angle)*v.speed*dt;if(!blocked(next,v.tank?28.0f:24.0f))v.p=next;else{v.speed*=-.18f;v.health-=3;}
        }
        player.p=v.p;player.angle=v.angle;
        if(v.health<=0){v.destroyed=true;v.controlled=false;player.car=-1;player.health-=12;notice("VEHICLE WRECKED");}
    }
    void updateTraffic(float dt){
        for(auto& c:cars){if(c.controlled||c.destroyed||c.tank||c.aircraft)continue;c.p+=c.velocity*dt;
            if(std::abs(c.p.x)>WORLD_LIMIT) c.p.x=-c.p.x;
            if(std::abs(c.p.y)>WORLD_LIMIT) c.p.y=-c.p.y;
            if(std::abs(c.velocity.x)>1){if(c.velocity.x>0)c.p.x+=.01f;}
        }
    }
    void updateNPCs(float dt){
        for(auto& n:npcs){if(!n.alive)continue;n.anim+=dt*7;n.fireTimer-=dt;float d=distance(n.p,player.p);bool hostile=n.type==1||n.type==2;
            if(n.type==0&&player.wanted>0&&d<170){n.target=n.p+(n.p-player.p);}
            else if(hostile&&d<(n.type==1?360.0f:650.0f)){n.target=player.p;if(n.fireTimer<=0){fireNPC(n);n.fireTimer=n.type==1?1.25f:1.0f;}}
            else if(n.type==1&&n.territory>=0&&!zones[static_cast<size_t>(n.territory)].captured)n.target=zones[static_cast<size_t>(n.territory)].p;
            else if(distance(n.p,n.target)<20)n.target={n.p.x+random(-160,160),n.p.y+random(-160,160)};
            Vec2 step=normalized(n.target-n.p)*n.speed*dt;Vec2 p=n.p+step;if(!blocked(p,9))n.p=p;else n.target={n.p.x+random(-100,100),n.p.y+random(-100,100)};
            if(length(step)>.1f)n.angle=std::atan2(step.y,step.x);
        }
        if(player.car<0){for(auto& n:npcs)if(n.alive&&n.type==0&&distance(n.p,player.p)<18){player.health=std::max(0.0f,player.health-5*dt);}}
    }
    void fireNPC(Npc& n){float a=angleTo(n.p,player.p);Bullet b;b.p=n.p+fromAngle(a)*18;b.velocity=fromAngle(a)*random(330,410);b.damage=n.type==1?7:10;b.fromPlayer=false;bullets.push_back(b);}
    void hitNPC(Npc& n,float damage){n.hp-=damage;if(n.hp<=0){n.alive=false;if(n.type==1){player.cash+=90;player.wanted=std::min(5.0f,player.wanted+.35f);}else if(n.type==0){player.wanted=std::min(5.0f,player.wanted+.65f);}else player.cash+=30;}}
    void updateBullets(float dt){
        for(auto& b:bullets){b.p+=b.velocity*dt;b.life-=dt;if(b.life<=0)continue;
            if(b.fromPlayer){for(auto& n:npcs)if(n.alive&&distance(n.p,b.p)<20){hitNPC(n,b.damage);b.life=0;break;}
                if(b.life>0)for(auto& c:cars)if(!c.destroyed&&distance(c.p,b.p)<24){c.health-=b.damage*.45f;if(c.health<=0)c.destroyed=true;b.life=0;break;}}
            else if(distance(player.p,b.p)<18&&player.invulnerable<=0){player.health-=b.damage;player.invulnerable=.3f;b.life=0;}
        }
        bullets.erase(std::remove_if(bullets.begin(),bullets.end(),[](const Bullet& b){return b.life<=0;}),bullets.end());
    }
    void updateZones(float dt){guardsRemaining=0;for(auto& z:zones){if(z.captured)continue;int guards=0;for(auto& n:npcs)if(n.alive&&n.type==1&&distance(n.p,z.p)<z.radius+110)guards++;if(&z==&zones[0])guardsRemaining=guards;
            if(distance(player.p,z.p)<z.radius&&guards==0){z.progress=std::min(100.0f,z.progress+dt*12);if(z.progress>=100){z.captured=true;player.cash+=z.reward;notice(z.name+" CAPTURED  +$"+std::to_string(z.reward));}}
        }}
    void updateWanted(float dt){if(player.wanted>0){bool nearby=false;for(auto& n:npcs)if(n.alive&&n.type==2&&distance(n.p,player.p)<520){nearby=true;break;}if(!nearby)player.wanted=std::max(0.0f,player.wanted-dt*.025f);policeTimer+=dt;if(policeTimer>15&&player.wanted<.5f){player.wanted=0;policeTimer=0;}}}
    void updateDelivery(float){if(!delivery)return;if(distance(player.p,deliveryTarget)<95&&player.car>=0){player.cash+=deliveryReward;delivery=false;hasGps=false;notice("CAR DELIVERED  +$"+std::to_string(deliveryReward));}}
    void restart(){player=Player{};player.p={-72,28};screen=Screen::Playing;delivery=false;hasGps=false;bullets.clear();setupWeapons();generateCity();createTraffic();spawnNPCs();cameraX=player.p.x;cameraY=player.p.y;save();notice("CITY RESTARTED");}
    void save(){std::ofstream f("bombo_save.dat");if(!f)return;f<<player.p.x<<' '<<player.p.y<<' '<<player.health<<' '<<player.cash<<' '<<player.wanted<<' '<<player.weapon<<' '<<hasGps<<' '<<gps.x<<' '<<gps.y<<'\n';for(auto&w:weapons)f<<w.owned<<' '<<w.ammo<<' '<<w.reserve<<'\n';for(auto&z:zones)f<<z.captured<<' '<<z.progress<<'\n';}
    void loadSave(){std::ifstream f("bombo_save.dat");if(!f)return;int gpsFlag=0;f>>player.p.x>>player.p.y>>player.health>>player.cash>>player.wanted>>player.weapon>>gpsFlag>>gps.x>>gps.y;hasGps=gpsFlag!=0;for(auto&w:weapons){int own=0;f>>own>>w.ammo>>w.reserve;w.owned=own!=0;}for(auto&z:zones){int captured=0;if(f>>captured>>z.progress)z.captured=captured!=0;}if(!f||player.health<=0||player.health>100){player=Player{};return;}player.weapon=std::max(0,std::min(6,player.weapon));}

    void renderWorld(){renderer.camera={cameraX,cameraY};const float left=cameraX-renderer.width/2.0f-280,top=cameraY-renderer.height/2.0f-280;
        renderer.rect(0,0,renderer.width,renderer.height,{.18f,.28f,.18f,1});
        for(float y=std::floor(top/256)*256;y<top+renderer.height+512;y+=256)for(float x=std::floor(left/256)*256;x<left+renderer.width+512;x+=256)renderer.tile(768,x,y,256,256);
        const int minCell=static_cast<int>(std::floor((left-ROAD)/CELL))-1,maxCell=static_cast<int>(std::ceil((left+renderer.width+ROAD)/CELL))+1;
        const int minRow=static_cast<int>(std::floor((top-ROAD)/CELL))-1,maxRow=static_cast<int>(std::ceil((top+renderer.height+ROAD)/CELL))+1;
        for(int i=minCell;i<=maxCell;i++){float roadW=(std::abs(i)%4==0)?ROAD*1.42f:ROAD;for(float y=std::floor((top-400)/256)*256;y<top+renderer.height+500;y+=256){renderer.tile(0,i*CELL-roadW/2,y,roadW,256);renderer.tile(256,i*CELL-roadW/2-15,y,15,256);renderer.tile(256,i*CELL+roadW/2,y,15,256);}}
        for(int j=minRow;j<=maxRow;j++){float roadW=(std::abs(j)%4==0)?ROAD*1.42f:ROAD;for(float x=std::floor((left-400)/256)*256;x<left+renderer.width+500;x+=256){renderer.tile(0,x,j*CELL-roadW/2,256,roadW);renderer.tile(256,x,j*CELL-roadW/2-15,256,15);renderer.tile(256,x,j*CELL+roadW/2,256,15);}}
        // Road markings and curb edges improve the city read without any 3D geometry.
        for(int i=minCell;i<=maxCell;i++){
            const float x=i*CELL;
            renderer.worldLine({x-ROAD/2,cameraY-renderer.height/2.0f},{x-ROAD/2,cameraY+renderer.height/2.0f},{.66f,.70f,.62f,.42f},2);
            renderer.worldLine({x+ROAD/2,cameraY-renderer.height/2.0f},{x+ROAD/2,cameraY+renderer.height/2.0f},{.66f,.70f,.62f,.42f},2);
            for(float y=std::floor(top/112.0f)*112.0f;y<top+renderer.height+112;y+=112)
                renderer.worldRect(x-2,y,4,30,{.88f,.76f,.43f,.78f});
        }
        for(int j=minRow;j<=maxRow;j++){
            const float y=j*CELL;
            renderer.worldLine({cameraX-renderer.width/2.0f,y-ROAD/2},{cameraX+renderer.width/2.0f,y-ROAD/2},{.66f,.70f,.62f,.42f},2);
            renderer.worldLine({cameraX-renderer.width/2.0f,y+ROAD/2},{cameraX+renderer.width/2.0f,y+ROAD/2},{.66f,.70f,.62f,.42f},2);
            for(float x=std::floor(left/112.0f)*112.0f;x<left+renderer.width+112;x+=112)
                renderer.worldRect(x,y-2,30,4,{.88f,.76f,.43f,.78f});
        }
        for(auto& z:zones){float sx=z.p.x-cameraX+renderer.width/2.0f,sy=z.p.y-cameraY+renderer.height/2.0f;renderer.circle(sx,sy,z.radius,z.captured?Color{.2f,.9f,.6f,.18f}:Color{.95f,.35f,.3f,.18f},false);}
        struct Item{float y;int type;size_t index;};std::vector<Item> items;items.reserve(buildings.size()+props.size()+cars.size()+npcs.size()+1);
        const float pad=400;for(size_t i=0;i<buildings.size();i++){auto& b=buildings[i];if(std::abs(b.p.x-cameraX)<renderer.width/2+pad&&std::abs(b.p.y-cameraY)<renderer.height/2+pad)items.push_back({b.p.y+b.h*.24f,0,i});}
        for(size_t i=0;i<props.size();i++){auto&p=props[i];if(std::abs(p.p.x-cameraX)<renderer.width/2+pad&&std::abs(p.p.y-cameraY)<renderer.height/2+pad)items.push_back({p.p.y+28,1,i});}
        for(size_t i=0;i<cars.size();i++){auto&c=cars[i];if(!c.destroyed&&std::abs(c.p.x-cameraX)<renderer.width/2+pad&&std::abs(c.p.y-cameraY)<renderer.height/2+pad)items.push_back({c.p.y+28,2,i});}
        for(size_t i=0;i<npcs.size();i++){auto&n=npcs[i];if(n.alive&&std::abs(n.p.x-cameraX)<renderer.width/2+pad&&std::abs(n.p.y-cameraY)<renderer.height/2+pad)items.push_back({n.p.y+18,3,i});}
        if(player.car<0) items.push_back({player.p.y+22,4,0});
        std::stable_sort(items.begin(),items.end(),[](const Item&a,const Item&b){return a.y<b.y;});
        for(auto&it:items){if(it.type==0)drawBuilding(buildings[it.index]);else if(it.type==1)drawProp(props[it.index]);else if(it.type==2)drawCar(cars[it.index]);else if(it.type==3)drawNpc(npcs[it.index]);else drawPlayer();}
