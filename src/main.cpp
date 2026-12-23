#include <switch.h>
#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>

static void color(SDL_Renderer* r,int a,int b,int c){SDL_SetRenderDrawColor(r,a,b,c,255);}
static void rect(SDL_Renderer* r,int x,int y,int w,int h){SDL_Rect q{x,y,w,h};SDL_RenderFillRect(r,&q);}
static void digit(SDL_Renderer* r,int n,int x,int y,int s){
 static const unsigned masks[]={63,6,91,79,102,109,125,7,127,111};
 const int a[7][4]={{1,0,4,1},{5,1,1,4},{5,6,1,4},{1,10,4,1},{0,6,1,4},{0,1,1,4},{1,5,4,1}};
 for(int i=0;i<7;i++) if(masks[n]&(1u<<i)) rect(r,x+a[i][0]*s,y+a[i][1]*s,a[i][2]*s,a[i][3]*s);
}
static void number(SDL_Renderer* r,int n,int x,int y,int s){
 char b[16]; std::snprintf(b,sizeof(b),"%d",n);
 for(int i=0;b[i];i++) digit(r,b[i]-'0',x+i*7*s,y,s);
}
int main(){
 if(SDL_Init(SDL_INIT_VIDEO)!=0) return 1;
 SDL_Window* w=SDL_CreateWindow("TeslaNX2 - SIMULATION",0,0,1920,1080,SDL_WINDOW_FULLSCREEN);
 if(!w){SDL_Quit();return 2;}
 SDL_Renderer* r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 if(!r) r=SDL_CreateRenderer(w,-1,SDL_RENDERER_SOFTWARE);
 if(!r){SDL_DestroyWindow(w);SDL_Quit();return 3;}
 SDL_RenderSetLogicalSize(r,1920,1080);
 padConfigureInput(1,HidNpadStyleSet_NpadStandard);
 PadState pad;padInitializeDefault(&pad);
 int speed=0; bool run=true;
 while(run && appletMainLoop()){
  SDL_Event e;while(SDL_PollEvent(&e)) if(e.type==SDL_QUIT)run=false;
  padUpdate(&pad); auto buttons=padGetButtonsDown(&pad);
  if(buttons&HidNpadButton_Plus)break;
  if(buttons&HidNpadButton_Up) speed= speed<195?speed+5:200;
  if(buttons&HidNpadButton_Down) speed= speed>5?speed-5:0;
  color(r,8,12,18);SDL_RenderClear(r);
  for(int i=0;i<=100;i++){
   double a=(140.0+i*2.6)*3.141592653589793/180.0;
   if(i<=speed/2)color(r,80,220,180);else color(r,45,55,67);
   SDL_RenderDrawLine(r,960+int(340*cos(a)),500+int(340*sin(a)),960+int(365*cos(a)),500+int(365*sin(a)));
  }
  color(r,235,240,245);number(r,speed,960-(speed>=100?3:speed>=10?2:1)*105,365,30);
  color(r,65,200,160);rect(r,100,900,390,24);color(r,40,50,60);rect(r,490,900,110,24);
  color(r,235,240,245);number(r,78,100,740,12);number(r,342,1450,740,12);
  // Amber striped banner permanently identifies demo mode visually.
  color(r,200,145,35);for(int i=0;i<1920;i+=48)rect(r,i,0,24,16);
  SDL_RenderPresent(r);
 }
 SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();return 0;
}
