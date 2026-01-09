#include "headers/AICharacter.h"
#include <SDL2/SDL_render.h>

const int SCREEN_WIDTH = 1600;

AICharacter::AICharacter(SDL_Renderer* /*renderer*/, int x, int y, 
                         std::string name, int hp, int atk, int def, int frameWidth, int frameHeight, int scale) : Character(name, hp, atk, def, x, y, frameWidth, frameHeight, scale) {
    dir = LEFT;

    destRect.x = x;
    destRect.y = y;
}

AICharacter::~AICharacter() {}

void AICharacter::update(float dt) {
    Character::update(dt);
}

bool AICharacter::isTransformationStarting() const {return false;}

void AICharacter::decideAction(float /*dt*/, int /*playerX*/) {
    
}