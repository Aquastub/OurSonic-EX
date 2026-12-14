#include "engine/Game.hpp"
#include <algorithm>
#include <cmath>
namespace OurSonic {
bool Game::initialize(){if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMEPAD)){SDL_Log("SDL_Init: %s",SDL_GetError());return false;}
 if(!SDL_CreateWindowAndRenderer("OurSonic EX — Chunk Editor",960,540,SDL_WINDOW_RESIZABLE,&window_,&renderer_)){SDL_Log("Window creation failed: %s",SDL_GetError());SDL_Quit();return false;}SDL_SetRenderVSync(renderer_,1);world_.createDemoWorld(renderer_);running_=true;return true;}
void Game::run(){constexpr double step=1.0/60.0;double acc=0;Uint64 prev=SDL_GetPerformanceCounter();double freq=double(SDL_GetPerformanceFrequency());while(running_){Uint64 now=SDL_GetPerformanceCounter();acc+=std::min(double(now-prev)/freq,.25);prev=now;processEvents();while(acc>=step){update(step);acc-=step;}render();}}
void Game::processEvents(){SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_EVENT_QUIT||(e.type==SDL_EVENT_KEY_DOWN&&e.key.key==SDLK_ESCAPE)){running_=false;continue;}
 if(e.type==SDL_EVENT_KEY_DOWN&&!e.key.repeat){switch(e.key.key){case SDLK_F2:playMode_=!playMode_;player_.reset(64,190);SDL_Log(playMode_?"Gameplay mode":"Chunk editor mode");break;case SDLK_1:tool_=Tool::Paint;SDL_Log("Tool: pixel paint");break;case SDLK_2:tool_=Tool::Collision;SDL_Log("Tool: collision");break;case SDLK_3:tool_=Tool::Angle;SDL_Log("Tool: surface angle (click to rotate 8 units)");break;
 case SDLK_F5:SDL_Log(world_.save(projectPath_)?"Project saved":"Project save failed");break;case SDLK_F9:SDL_Log(world_.load(projectPath_,renderer_)?"Project loaded":"Project load failed");break;
 case SDLK_LEFT:cameraX_-=64;break;case SDLK_RIGHT:cameraX_+=64;break;case SDLK_UP:cameraY_-=64;break;case SDLK_DOWN:cameraY_+=64;break;default:break;}}
 if(e.type==SDL_EVENT_MOUSE_WHEEL)zoom_=std::clamp(zoom_+e.wheel.y*.15F,.5F,6.F);
 if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&e.button.button==SDL_BUTTON_LEFT)editAtScreen(e.button.x,e.button.y);
 if(e.type==SDL_EVENT_MOUSE_MOTION&&(e.motion.state&SDL_BUTTON_LMASK))editAtScreen(e.motion.x,e.motion.y);
}}
void Game::editAtScreen(float sx,float sy){int wx=int(std::floor(sx/zoom_+cameraX_)),wy=int(std::floor(sy/zoom_+cameraY_));Chunk& c=world_.ensureChunkAt(wx,wy);int x=wx-c.worldX(),y=wy-c.worldY();
 if(tool_==Tool::Paint){c.setPixel(x,y,255,210,64);c.setCollision(x,y,true,c.angleAt(x,y));}else if(tool_==Tool::Collision){bool solid=!c.isSolid(x,y);c.setCollision(x,y,solid,c.angleAt(x,y));if(solid)c.setPixel(x,y,255,80,80);else c.setPixel(x,y,0,0,0,0);}else{const auto next=static_cast<std::uint8_t>(c.angleAt(x,y)+8);c.setCollision(x,y,c.isSolid(x,y),next);c.setPixel(x,y,180,100,255);}c.upload(renderer_);}
void Game::update(double dt){if(!playMode_)return;const bool* keys=SDL_GetKeyboardState(nullptr);PlayerInput input;input.left=keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT];input.right=keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT];input.jump=keys[SDL_SCANCODE_SPACE]||keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP];input.down=keys[SDL_SCANCODE_DOWN]||keys[SDL_SCANCODE_S];player_.update(world_,input,dt);}
void Game::render(){SDL_SetRenderDrawColor(renderer_,104,177,232,255);SDL_RenderClear(renderer_);world_.render(renderer_,cameraX_,cameraY_,zoom_);if(playMode_)player_.render(renderer_,cameraX_,cameraY_,zoom_);SDL_RenderPresent(renderer_);}
void Game::shutdown(){world_.clear();if(renderer_)SDL_DestroyRenderer(renderer_);if(window_)SDL_DestroyWindow(window_);renderer_=nullptr;window_=nullptr;SDL_Quit();}
}
