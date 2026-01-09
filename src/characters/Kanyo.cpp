#include "headers/Kanyo.h"
#include "headers/Character.h"
#include <SDL2/SDL_image.h>


Kanyo::Kanyo(SDL_Renderer* renderer, int x, int y)
    : Character("Kanyo", 100, 5, 20, x, y, 96, 96, 12)
{
    texIdle = loadTexture(renderer, "../textures/Kanyo/IDLE.png");

    texRun = loadTexture(renderer, "../textures/Kanyo/RUN.png");

    texAttack = loadTexture(renderer, "../textures/Kanyo/ATTACK.png");
    texAttack2 = loadTexture(renderer, "../textures/Kanyo/ATTACK 2.png");
    texAttack3 = loadTexture(renderer, "../textures/Kanyo/ATTACK 3.png");

    texHurt = loadTexture(renderer, "../textures/Kanyo/HURT.png");

    texJumpStart = loadTexture(renderer, "../textures/Kanyo/JUMP-START.png");
    texJumpTransition = loadTexture(renderer, "../textures/Kanyo/JUMP-TRANSITION.png");
    texJumpFall = loadTexture(renderer, "../textures/Kanyo/JUMP-FALL.png");

    texDash = loadTexture(renderer, "../textures/Kanyo/DASH.png");

    texSpecialAttack = loadTexture(renderer, "../textures/Kanyo/SPECIALATTACK.png");

    texAirAttack = loadTexture(renderer, "../textures/Kanyo/AIR ATTACK.png");

    texDefend = loadTexture(renderer, "../textures/Kanyo/DEFEND.png");

    texDeath = loadTexture(renderer, "../textures/Kanyo/DEATH.png");

    currentState = IDLE;
    currentTexture = texIdle;
    dir = Direction::RIGHT;
    invulnerabilityTimer = 0.0f;
}

Kanyo::~Kanyo()
{
    SDL_DestroyTexture(texIdle);
    SDL_DestroyTexture(texRun);
    SDL_DestroyTexture(texAttack);
    SDL_DestroyTexture(texHurt);
    SDL_DestroyTexture(texAttack2);
    SDL_DestroyTexture(texAttack3);
    SDL_DestroyTexture(texSpecialAttack);
    SDL_DestroyTexture(texJumpStart);
    SDL_DestroyTexture(texJumpFall);
    SDL_DestroyTexture(texJumpTransition);
    SDL_DestroyTexture(texDefend);
    SDL_DestroyTexture(texDeath);
    SDL_DestroyTexture(texDash);

}



void Kanyo::update(float dt)
{
    Character::update(dt);
    const int floorY = -105;
    if (destRect.y >= floorY) {
        destRect.y = floorY;
        velY = 0.0f;

        if (currentState == State::JUMP) {
            currentFrame = State::IDLE;
        }
        isGrounded = true;
        didDash = false;
    }
    if (currentState == IDLE) {
        currentTexture = texIdle;
        maxFrames = 10; 
        switchTime = 0.1f;
    } else if (currentState == RUN) {
        currentTexture = texRun;
        maxFrames = 16;
        switchTime = 0.05f;
    } else if (currentState == ATTACK) {
        switch (attackComboStep) {
            case 1:
                currentTexture = texAttack;
                maxFrames = 7;
                break;
            case 2:
                currentTexture = texAttack2;
                maxFrames = 7;
                break;
            case 3:
                currentTexture = texAttack3;
                maxFrames = 6;
                break;
        }
        switchTime = 0.05f;
    } else if (currentState == HURT) {
        currentTexture = texHurt;
        maxFrames = 4;
        switchTime = 0.05f;
    } else if (currentState == JUMP) {
        maxFrames = 3;
        switchTime = 0.08f;
        currentTexture = texJumpStart;
        if (velY > -100.0f) {
            currentTexture = texJumpTransition;
            currentFrame = 0;
        }
        if (velY > 100.0f) {
            currentTexture = texJumpFall;
            currentFrame = 0;
        }
        if (isGrounded) {
            setState(State::IDLE);
        }
    } else if (currentState == State::DASH) {
        maxFrames = 8;
        currentTexture = texDash;
        switchTime = 0.03f;
    } else if (currentState == State::SPECIALATTACK) {
        maxFrames = 14;
        currentTexture = texSpecialAttack;
        switchTime = 0.1f;
    } else if (currentState == State::DEFEND) {
        maxFrames = 3;
        currentTexture = texDefend;
        switchTime = 0.15f;
    } else if (currentState == State::COMBO) {
        maxFrames = 6;
        currentTexture = texAirAttack;
        switchTime = 0.1f;
    } else if (currentState == State::DEAD) {
        maxFrames = 9;
        currentTexture = texDeath;
        switchTime = 0.15f;
    }

    if (currentState == State::SPECIALATTACK) {
        stats.atk = 30;
    } else if (currentState == State::COMBO) {
        stats.atk = 20;
    } else if (attackComboStep == 3) {
        stats.atk = 15;
    } else if (attackComboStep == 2) {
        stats.atk = 10;
    } else {
        stats.atk = 5;
    }
}

void Kanyo::incrementMeter() {
    if (meterTimer > 0.0f) {
        return;
    }
    if (stats.meter < 100) {
        stats.meter += 15;
        if (stats.meter > 100) stats.meter = 100;
        meterTimer = MAX_METER_TIME;
        return;
    } 
}

