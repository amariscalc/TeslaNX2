#include <switch.h>
#include <switch/services/btmu.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <string>
struct Color{Uint8 r,g,b,a=255;};
static constexpr Color white{239,246,249}, muted{133,151,162}, teal{79,222,202}, amber{235,181,81}, dark{30,44,52};
static SDL_Renderer* r;
static TTF_Font *small,*medium,*large,*hero;
static void color(Color c){SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);}
static void rect(int x,int y,int w,int h,Color c){color(c);SDL_Rect q{x,y,w,h};SDL_RenderFillRect(r,&q);}
static void line(int x,int y,int xx,int yy,Color c){color(c);SDL_RenderDrawLine(r,x,y,xx,yy);}
static void text(TTF_Font* f,const std::string& s,int x,int y,Color c,int align=0){
 SDL_Surface* p=TTF_RenderUTF8_Blended(f,s.c_str(),SDL_Color{c.r,c.g,c.b,c.a});if(!p)return;
 SDL_Texture* t=SDL_CreateTextureFromSurface(r,p);if(t){SDL_Rect q{x-(align==1?p->w/2:align==2?p->w:0),y,p->w,p->h};SDL_RenderCopy(r,t,nullptr,&q);SDL_DestroyTexture(t);}SDL_FreeSurface(p);
}
static void arc(int cx,int cy,int radius,double start,double end,int thickness,Color c){
 color(c);for(int k=0;k<thickness;k++){int rr=radius-k;for(double a=start;a<end;a+=0.7){double b=std::min(a+0.7,end);double u=a*0.01745329252,v=b*0.01745329252;SDL_RenderDrawLine(r,cx+int(rr*cos(u)),cy+int(rr*sin(u)),cx+int(rr*cos(v)),cy+int(rr*sin(v)));}}
}
static void metric(const char* label,const char* value,int x,int y,int align=0,Color c=white){text(small,label,x,y,muted,align);text(large,value,x,y+38,c,align);}
int main(){
 if(R_FAILED(romfsInit()))return 1;
 if(SDL_Init(SDL_INIT_VIDEO)!=0){romfsExit();return 2;}
 if(TTF_Init()!=0){SDL_Quit();romfsExit();return 3;}
 SDL_Window* w=SDL_CreateWindow("TeslaNX2",0,0,1920,1080,SDL_WINDOW_FULLSCREEN);
 if(w){r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);if(!r)r=SDL_CreateRenderer(w,-1,SDL_RENDERER_SOFTWARE);}
 const char* font="romfs:/fonts/dashboard.ttf";
 small=TTF_OpenFont(font,25);medium=TTF_OpenFont(font,40);large=TTF_OpenFont(font,64);hero=TTF_OpenFont(font,260);
 if(r&&small&&medium&&large&&hero){
 SDL_RenderSetLogicalSize(r,1920,1080);
 padConfigureInput(1,HidNpadStyleSet_NpadStandard);PadState pad;padInitializeDefault(&pad);
 int target=0;double speed=0;bool running=true;
 bool diagnostic=false, initialized=false, scanning=false; Uint32 started=0,last=0; unsigned reports=0, signals=0; Event scanEvent{}; bool eventOpen=false; u16 filter=1; std::string status="Press A to start BLE test";
 auto stop=[&](){if(scanning){btmuStopBleScanForGeneral();scanning=false;}if(eventOpen){eventClose(&scanEvent);eventOpen=false;}if(initialized){btmuExit();initialized=false;}};
 while(running&&appletMainLoop()){
 SDL_Event e;while(SDL_PollEvent(&e))if(e.type==SDL_QUIT)running=false;
 padUpdate(&pad);auto b=padGetButtonsDown(&pad);if(b&HidNpadButton_Plus)break;
 if(b&HidNpadButton_X){stop();diagnostic=!diagnostic;status="Press A to start BLE test";}
 if(diagnostic){
 if((b&HidNpadButton_Y)&&!initialized){filter=filter==1?0xFFFF:1;status=filter==1?"Filter 0001 selected":"Filter FFFF selected";}
 if((b&HidNpadButton_A)&&!initialized){
 Result rc=btmuInitialize();char msg[96];std::snprintf(msg,sizeof(msg),"btmuInitialize: 0x%08X",(unsigned)rc);status=msg;
 if(R_SUCCEEDED(rc)){initialized=true;BtdrvBleAdvertisePacketParameter param{};rc=btmuAcquireBleScanEvent(&scanEvent);eventOpen=R_SUCCEEDED(rc);
 if(eventOpen)rc=btmuGetBleScanFilterParameter(filter,&param);
 if(R_SUCCEEDED(rc)){rc=btmuStartBleScanForGeneral(param);scanning=R_SUCCEEDED(rc);started=SDL_GetTicks();last=0;reports=0;signals=0;}
 std::snprintf(msg,sizeof(msg),"BLE scan setup: 0x%08X",(unsigned)rc);status=msg;if(!scanning)stop();}
 }
 if(scanning&&eventOpen&&R_SUCCEEDED(eventWait(&scanEvent,0)))signals++;
 if(scanning&&SDL_GetTicks()-last>=1000){last=SDL_GetTicks();BtdrvBleScanResult results[10]{};u8 count=0;Result rc=btmuGetBleScanResultsForGeneral(results,10,&count);if(R_SUCCEEDED(rc))reports+=count;char msg[96];std::snprintf(msg,sizeof(msg),"Scan: 0x%08X | reports: %u | events: %u",(unsigned)rc,reports,signals);status=msg;if(R_FAILED(rc)||last-started>=30000)stop();}
 if(b&HidNpadButton_B){stop();status="Stopped";}
 color({5,8,12});SDL_RenderClear(r);text(large,"BLUETOOTH DIAGNOSTICS",960,120,white,1);text(medium,status,960,450,teal,1);text(small,filter==1?"FILTER 0001 | 30 SEC":"FILTER FFFF | 30 SEC",960,550,muted,1);text(small,"A START | B STOP | Y FILTER | X DASHBOARD | + EXIT",960,900,muted,1);SDL_RenderPresent(r);SDL_Delay(16);continue;
 }
 if(b&HidNpadButton_Up)target=std::min(200,target+5);
 if(b&HidNpadButton_Down)target=std::max(0,target-5);
 speed+=(target-speed)*0.12;
 color({5,8,12});SDL_RenderClear(r);
 text(medium,"TESLA NX2",65,48,white);text(small,"PERFORMANCE",960,60,muted,1);text(small,"SIMULATION - NOT LIVE",1855,60,amber,2);
 for(int i=0;i<4;i++)text(medium,std::string(1,"PRND"[i]),870+i*60,130,i==(target?3:0)?teal:muted,1);
 arc(960,510,365,145,395,17,dark);arc(960,510,365,145,145+250*speed/200,17,teal);
 for(int i=0;i<=60;i++){double a=(145+i*250.0/60)*0.01745329252;int q=i%5==0?325:340;line(960+int(q*cos(a)),510+int(q*sin(a)),960+int(348*cos(a)),510+int(348*sin(a)),i<=speed*0.3?teal:dark);}
 text(hero,std::to_string(int(speed+0.5)),960,300,white,1);text(medium,"km/h",960,605,muted,1);
 metric("MOTOR POWER",target?"24 kW":"0 kW",65,290);metric("EFFICIENCY","148 Wh/km",65,505);
 metric("SPEED LIMIT","--",1855,290,2);metric("OUTSIDE","21 C",1855,505,2);
 text(small,"REGEN",640,735,teal);text(small,"POWER",1280,735,muted,2);rect(640,780,640,8,dark);rect(960,780,int(speed*1.6),8,white);rect(958,769,4,30,muted);
 line(65,850,1855,850,dark);
 metric("BATTERY","78%",65,875,0,teal);metric("ESTIMATED RANGE","342 km",960,875,1);metric("TRIP DISTANCE","42.8 km",1855,875,2);
 text(small,"D-PAD: SPEED     X BLE TEST     + EXIT",960,1030,muted,1);
 SDL_RenderPresent(r);SDL_Delay(8);
 }
 stop();
 }
 for(auto f:{small,medium,large,hero})if(f)TTF_CloseFont(f);
 if(r)SDL_DestroyRenderer(r);if(w)SDL_DestroyWindow(w);TTF_Quit();SDL_Quit();romfsExit();return 0;
}
