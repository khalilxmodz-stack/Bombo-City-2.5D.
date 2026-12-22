enum class Screen { Menu, Playing, Paused, Map, Shop, GameOver };

class Game {
public:
    Renderer renderer; Screen screen=Screen::Menu; Player player; std::vector<Building> buildings; std::vector<Prop> props; std::vector<Vehicle> cars; std::vector<Npc> npcs; std::vector<Bullet> bullets; std::vector<Territory> zones;
    std::array<Weapon,7> weapons; std::vector<int> owned; Vec2 gps{}; bool hasGps=false; std::string gpsLabel="NO DESTINATION";
    int guardsRemaining=4; float cameraX=-72,cameraY=28,saveTimer=0,policeTimer=0,toastTime=0; std::string toastMessage="";
    bool touchMode=false,mouseDown=false,fireHeld=false,moveHeld=false; Vec2 moveInput{},joystickCenter{}; SDL_FingerID joystickFinger=-1,fireFinger=-1; bool joystickActive=false; Vec2 touchAim{}; bool touchAimValid=false; int lastPointerX=0,lastPointerY=0; bool delivery=false; Vec2 deliveryTarget{4*CELL,-3*CELL}; int deliveryReward=900;
    std::mt19937 rng{0xB0B0C17u};

    Game() { setupWeapons(); }
    float random(float a,float b){std::uniform_real_distribution<float>d(a,b);return d(rng);}
    int randomInt(int a,int b){std::uniform_int_distribution<int>d(a,b);return d(rng);}
    bool chance(float v){return random(0,1)<v;}
    void setupWeapons() {
        weapons[0]={"9MM PISTOL",12,12,72,32,.28f,670,.035f,1.05f,1,0,false,true,{137,584,134,90,0}};
        weapons[1]={"COMPACT SMG",30,30,150,17,.095f,720,.09f,1.35f,1,0,false,true,{1244,579,180,107,0}};
        weapons[2]={"TACTICAL SHOTGUN",7,7,42,15,.72f,610,.36f,1.5f,7,0,false,true,{800,592,312,74,0}};
        weapons[3]={"ASSAULT RIFLE",30,30,120,27,.15f,850,.045f,1.45f,1,0,false,true,{432,563,294,126,0}};
        weapons[4]={"RPG-7 LAUNCHER",1,0,0,175,1.15f,520,.012f,2.25f,1,12000,true,false,{432,563,294,126,0}};
        weapons[5]={"LIGHT MACHINEGUN",60,0,0,14,.065f,900,.075f,2.35f,1,9000,false,false,{432,563,294,126,0}};
        weapons[6]={"DOUBLE MACHINEGUN",100,0,0,12,.075f,930,.085f,2.75f,2,17500,false,false,{432,563,294,126,0}};
    }
    bool init(const std::string& assetRoot) {
        const bool hasSprites=renderer.sprites.load(assetRoot+"/atlases/sprites.png",renderer.native);
        const bool hasGround=renderer.ground.load(assetRoot+"/atlases/ground.png",renderer.native);
        const bool hasExtra=renderer.extra.load(assetRoot+"/atlases/extra.png",renderer.native);
        const bool hasWalk=renderer.walk.load(assetRoot+"/atlases/walk.png",renderer.native);
        if(!(hasSprites&&hasGround&&hasExtra&&hasWalk))
            std::cerr << "Some original atlases are missing. Using built-in placeholder art; run tools/extract_assets.py with the original KIX CITY HTML to restore them.\n";
        generateCity(); createTraffic(); spawnNPCs(); loadSave(); cameraX=player.p.x; cameraY=player.p.y; return true;
    }
    void notice(const std::string& s){toastMessage=s;toastTime=2.1f;}
    Sprite carSprite(int id) const {
        switch(id){case 0:return {132,12,153,314,0};case 1:return {495,15,149,310,0};case 2:return {873,13,148,312,0};case 3:return {1269,9,124,319,0};
        case 4:return {86,4,146,274,1};case 5:return {84,3,144,314,1};case 6:return {83,2,151,318,1};case 7:return {86,2,144,318,1};
        case 8:return {84,317,150,286,1};case 9:return {386,307,171,320,1};case 10:return {658,307,260,283,1};case 11:return {951,307,301,289,1};default:return {132,12,153,314,0};}
    }
    Sprite buildingSprite(int id) const {
        // Exact source rectangles from the original SPR / SPR2 tables.
        switch(id){
            case 0:return {92,702,237,298,0};       // shop
            case 1:return {464,705,232,294,0};      // apartment
            case 2:return {819,713,305,286,0};      // warehouse
            case 3:return {0,627,314,313,1};        // policeHQ
            case 4:return {314,627,313,313,1};      // militaryBase
            case 5:return {627,627,313,313,1};      // convenience
            case 6:return {940,627,314,313,1};      // restaurant
            case 7:return {0,940,314,314,1};        // apartmentHigh
            case 8:return {314,940,313,314,1};      // office
            case 9:return {627,940,313,314,1};      // warehouse2
            default:return {92,702,237,298,0};
        }
    }
    void generateCity() {
        buildings.clear();props.clear();zones.clear();
        zones.push_back({"OLD PORT",{-2*CELL+CELL*.5f,-2*CELL+CELL*.5f},118,0,850,false});
        zones.push_back({"NEON MARKET",{2*CELL+CELL*.5f,-1*CELL+CELL*.5f},118,0,1250,false});
        zones.push_back({"IRON YARD",{1*CELL+CELL*.5f,2*CELL+CELL*.5f},130,0,1800,false});
        for(int j=-8;j<=8;j++)for(int i=-8;i<=8;i++){
            Vec2 center{i*CELL+CELL*.5f,j*CELL+CELL*.5f}; const float r=static_cast<float>((i*127+j*311+99173)&0xffff)/65535.0f;
            const bool specialPolice=i==-1&&j==-1, specialMilitary=i==3&&j==2, airport=i==-4&&j==3, harbor=i==7&&j==-7;
            const bool specialService=(i==5&&j==-4)||(i==-7&&j==-2)||(i==1&&j==-6)||(i==-6&&j==1)||(i==7&&j==3);
            if(specialPolice||specialMilitary||airport||harbor||specialService){int spr=specialPolice?3:(specialMilitary?4:(airport?8:(harbor?9:((i==1&&j==-6)?8:((i==-7&&j==-2)?7:((i==-6&&j==1)?0:6))))));
                buildings.push_back({center,326,326,spr,!specialPolice&&!specialMilitary,specialPolice?"CENTRAL POLICE HQ":(specialMilitary?"DEFENCE COMMAND":(airport?"KIX INTERNATIONAL AIRPORT":(harbor?"NORTH HARBOR":"SPECIAL BUILDING")))});
                if(specialMilitary){props.push_back({{center.x-180,center.y+180},3,1});props.push_back({{center.x+180,center.y+180},3,1});}
                if(airport){props.push_back({{center.x,center.y+90},4,1});}
                continue;
            }
            if(r<.055f){props.push_back({center,0,1});for(int k=0;k<8;k++)props.push_back({{center.x+random(-130,130),center.y+random(-130,130)},1,random(.22f,.36f)});continue;}
            const bool industrial=(i>=4&&j>=0),residential=(i<=-4||j>=5),commercial=(i>=-2&&i<=3&&j>=-4&&j<=2);
            for(int slot=0;slot<4;slot++){
                const float ox=(slot%2==0?-101.0f:101.0f),oy=(slot<2?-101.0f:101.0f);
                int type=0;if(industrial)type=chance(.55f)?2:5;else if(residential)type=chance(.6f)?1:3;else if(commercial)type=chance(.4f)?4:(chance(.5f)?0:6);else type=randomInt(0,5);
                if(i==0&&j==1&&slot==0)type=0;
                buildings.push_back({{center.x+ox+random(-3,3),center.y+oy+random(-3,3)},178,178,type,true,"CITY BUILDING"});
            }
            if(r>.58f)props.push_back({{center.x+random(-190,190),center.y-190},1,random(.22f,.29f)});
            if(r>.76f)props.push_back({{center.x-190,center.y+random(-120,120)},2,1});
        }
    }
    void createTraffic() {
        cars.clear();
        cars.push_back({{22,24},{},0,0,100,0,true,false,false,false,false,false});
        for(int i=0;i<56;i++){
            const bool horizontal=chance(.5f);const int line=randomInt(-8,8);const int dir=chance(.5f)?1:-1;Vehicle c;
            c.p=horizontal?Vec2{random(-WORLD_LIMIT,WORLD_LIMIT),line*CELL+(dir>0?-23.0f:23.0f)}:Vec2{line*CELL+(dir>0?-23.0f:23.0f),random(-WORLD_LIMIT,WORLD_LIMIT)};
            c.angle=horizontal?(dir>0?0:PI):(dir>0?PI/2:-PI/2);c.speed=random(58,105);c.velocity=fromAngle(c.angle)*c.speed;c.sprite=randomInt(0,7);cars.push_back(c);
        }
        const Vec2 military{3*CELL+CELL*.5f,2*CELL+CELL*.5f};
        Vehicle tank1;tank1.p={military.x-72,military.y+50};tank1.sprite=9;tank1.tank=true;tank1.health=280;cars.push_back(tank1);
        Vehicle tank2=tank1;tank2.p={military.x+78,military.y+44};cars.push_back(tank2);
        Vehicle plane;plane.p={-4*CELL+CELL*.5f-78,3*CELL+CELL*.5f+5};plane.sprite=11;plane.aircraft=true;plane.health=420;cars.push_back(plane);
        Vehicle jet=plane;jet.p={military.x+5,military.y-92};jet.sprite=10;jet.health=260;cars.push_back(jet);
