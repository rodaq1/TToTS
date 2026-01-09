#pragma once
#include "Character.h"
#include <SDL2/SDL.h>


class Kanyo : public Character {
public:
    Kanyo(SDL_Renderer *renderer, int x, int y);
    ~Kanyo();

    void update(float dt) override;
    void incrementMeter() override;

private:
    SDL_Texture* texIdle;

    SDL_Texture* texRun;

    SDL_Texture* texAttack;
    SDL_Texture* texAttack2;
    SDL_Texture* texAttack3;

    SDL_Texture* texHurt;

    SDL_Texture* texJumpStart;
    SDL_Texture* texJumpTransition;
    SDL_Texture* texJumpFall;

    SDL_Texture* texDash;

    SDL_Texture* texSpecialAttack;

    SDL_Texture* texAirAttack;

    SDL_Texture* texDefend;
    SDL_Texture* texDeath;

};
