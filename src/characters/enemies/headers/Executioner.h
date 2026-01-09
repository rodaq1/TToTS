#pragma once

#include "AICharacter.h"
#include <SDL2/SDL_render.h>

class Executioner : public AICharacter {
private:
  SDL_Texture *texAtk1;
  SDL_Texture *texAtk2;
  SDL_Texture *texDeath;
  SDL_Texture *texHurt;
  SDL_Texture *texIdle;
  SDL_Texture *texRun;


public:
  Executioner(SDL_Renderer *renderer, int x, int y);

  virtual ~Executioner();
  SDL_Rect getHitbox() override;
  SDL_Rect getHurtbox() override;

  void decideAction(float dt, int playerX) override;
  void render(SDL_Renderer *renderer) override;
  void update(float dt) override;
  void incrementMeter() override;

};