#pragma once

#include "AICharacter.h"
#include <SDL2/SDL_render.h>

class Demon : public AICharacter {
private:
  SDL_Texture *texAtk1;
  SDL_Texture *texAtk2;
  SDL_Texture *texAtk3;
  SDL_Texture *texDeath;
  SDL_Texture *texDefend;
  SDL_Texture *texHurt;
  SDL_Texture *texIdle;
  SDL_Texture *texJumpAttack;
  SDL_Texture *texRun;
  // transformation
  SDL_Texture *texShout;
  // flame version
  SDL_Texture *texAtk1F;
  SDL_Texture *texAtk2F;
  SDL_Texture *texAtk3F;
  SDL_Texture *texDeathF;
  SDL_Texture *texDefendF;
  SDL_Texture *texHurtF;
  SDL_Texture *texIdleF;
  SDL_Texture *texJumpAttackF;
  SDL_Texture *texRunF;

  bool isTransformed;
  float defendTimer;

public:
  Demon(SDL_Renderer *renderer, int x, int y);

  virtual ~Demon();
  void decideAction(float dt, int playerX) override;
  SDL_Rect getHitbox() override;
  void render(SDL_Renderer *renderer) override;
  bool isTransformationStarting() const override {
    return currentState == State::TRANSFORM; 
  }
  void update(float dt) override;
  void incrementMeter() override;

};