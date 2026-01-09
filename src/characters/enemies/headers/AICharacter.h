#pragma once

#include "../../headers/Character.h"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>

class AICharacter : public Character {

public: 
    virtual bool isTransformationStarting() const;
    virtual void decideAction(float dt, int playerX);

    AICharacter(SDL_Renderer* renderer, int x, int y, 
                std::string name, int hp, int atk, int def, int frameWidth, int frameHeight, int scale);
    virtual ~AICharacter();

    void update(float dt) override;

};