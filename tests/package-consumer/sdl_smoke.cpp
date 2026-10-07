#include <Frontend/Graphics/GfxRenderer.h>
#include <cstdio>
int main() {
  if(SDL_Init(SDL_INIT_VIDEO)!=0) return 31;
  SDL_Window* w=SDL_CreateWindow("dummy render",0,0,32,32,SDL_WINDOW_HIDDEN);
  if(!w) return 32;
  SDL_Renderer* r=SDL_CreateRenderer(w,-1,SDL_RENDERER_SOFTWARE|SDL_RENDERER_TARGETTEXTURE);
  if(!r) return 33;
  GfxRenderer* g=GfxRenderer::createSDL(r,w);
  if(!g) return 34;
  g->setDrawColor(31,63,127,255); g->clear();
  GfxRect p={15,15,1,1}; unsigned char pixel[4]={0,0,0,0};
  if(SDL_RenderReadPixels(r,&p,SDL_PIXELFORMAT_RGBA32,pixel,4)!=0) return 35;
  std::printf("clear pixel: %u,%u,%u,%u\n",pixel[0],pixel[1],pixel[2],pixel[3]);
  if(pixel[0]!=31 || pixel[1]!=63 || pixel[2]!=127) return 36;
  g->setDrawColor(255,0,0,255); GfxRect rect={10,10,10,10}; g->fillRect(&rect);
  if(SDL_RenderReadPixels(r,&p,SDL_PIXELFORMAT_RGBA32,pixel,4)!=0) return 37;
  std::printf("fill pixel: %u,%u,%u,%u\n",pixel[0],pixel[1],pixel[2],pixel[3]);
  if(pixel[0]!=255 || pixel[1]!=0 || pixel[2]!=0) return 38;
  g->present(); delete g; SDL_DestroyRenderer(r); SDL_DestroyWindow(w); SDL_Quit();
  std::puts("PASS: SDL create/clear/readback/fill/readback/present/cleanup"); return 0;
}
