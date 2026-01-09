#pragma once

#include "AICharacter.h"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>

class Wolf : public AICharacter {
private:
  SDL_Texture *texAtk1;
  SDL_Texture *texAtk2;
  SDL_Texture *texAtk3;
  SDL_Texture *texDeath;
  SDL_Texture *texHurt;
  SDL_Texture *texIdle;
  SDL_Texture *texJump;
  SDL_Texture *texRun;
  SDL_Texture *texDash;

public:
  Wolf(SDL_Renderer *renderer, int x, int y);

  virtual ~Wolf();
  SDL_Rect getHitbox() override;
  SDL_Rect getHurtbox() override;
  void decideAction(float dt, int playerX) override;
  void takeDmg(int amt) override;
  void render(SDL_Renderer *renderer) override;
  void update(float dt) override;
  void incrementMeter() override;
};