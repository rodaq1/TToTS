#include "headers/Demon.h"
#include "headers/AICharacter.h"
#include "../../GlobalFlags.h"
#include <SDL2/SDL_render.h>

Demon::Demon(SDL_Renderer* renderer, int x, int y) : AICharacter(renderer, x, y, "Demon", 400, 15, 20, 128, 100, 10) {
    //default textures
    texAtk1 = loadTexture(renderer, "../textures/enemies/Demon/ATTACK1.png");
    texAtk2 = loadTexture(renderer, "../textures/enemies/Demon/ATTACK2.png");
    texAtk3 = loadTexture(renderer, "../textures/enemies/Demon/ATTACK3.png");
    texDeath = loadTexture(renderer, "../textures/enemies/Demon/DEATH.png");
    texDefend = loadTexture(renderer, "../textures/enemies/Demon/DEFEND.png");
    texHurt = loadTexture(renderer, "../textures/enemies/Demon/HURT.png");
    texIdle = loadTexture(renderer, "../textures/enemies/Demon/IDLE.png");
    texJumpAttack = loadTexture(renderer, "../textures/enemies/Demon/JUMPATTACK.png");
    texRun = loadTexture(renderer, "../textures/enemies/Demon/RUN.png");
    //transformation
    texShout = loadTexture(renderer, "../textures/enemies/Demon/SHOUT.png");
    //flame version
    texAtk1F = loadTexture(renderer, "../textures/enemies/Demon/Flame/ATTACK1.png");
    texAtk2F = loadTexture(renderer, "../textures/enemies/Demon/Flame/ATTACK2.png");
    texAtk3F = loadTexture(renderer, "../textures/enemies/Demon/Flame/ATTACK3.png");
    texDeathF = loadTexture(renderer, "../textures/enemies/Demon/Flame/DEATH.png");
    texDefendF = loadTexture(renderer, "../textures/enemies/Demon/Flame/DEFEND.png");
    texHurtF = loadTexture(renderer, "../textures/enemies/Demon/Flame/HURT.png");
    texIdleF = loadTexture(renderer, "../textures/enemies/Demon/Flame/IDLE.png");
    texJumpAttackF = loadTexture(renderer, "../textures/enemies/Demon/Flame/JUMPATTACK.png");
    texRunF = loadTexture(renderer, "../textures/enemies/Demon/Flame/RUN.png");



    currentFrame = 1;
    animationTimer = 0.0f;

    currentState = IDLE;
    isTransformed = false;

    currentTexture = texIdle;
}


Demon::~Demon() {
    SDL_DestroyTexture(texAtk1);
    SDL_DestroyTexture(texAtk2);
    SDL_DestroyTexture(texAtk3);
    SDL_DestroyTexture(texDeath);
    SDL_DestroyTexture(texDefend);
    SDL_DestroyTexture(texHurt);
    SDL_DestroyTexture(texIdle);
    SDL_DestroyTexture(texJumpAttack);
    SDL_DestroyTexture(texRun);
    
    SDL_DestroyTexture(texShout);
    
    SDL_DestroyTexture(texAtk1F);
    SDL_DestroyTexture(texAtk2F);
    SDL_DestroyTexture(texAtk3F);
    SDL_DestroyTexture(texDeathF);
    SDL_DestroyTexture(texDefendF);
    SDL_DestroyTexture(texHurtF);
    SDL_DestroyTexture(texIdleF);
    SDL_DestroyTexture(texJumpAttackF);
    SDL_DestroyTexture(texRunF);
}

const int CHASE_THRESHOLD = 700; 
const int STOP_THRESHOLD = 200; 
const int ATTACK_RANGE = 300;  

void Demon::decideAction(float dt, int playerX) {
    if (currentState == State::ATTACK || currentState == State::HURT || 
        currentState == State::SPECIALATTACK || currentState == State::DEFEND ||
        currentState == State::DASH || currentState == State::TRANSFORM || currentState == State::DEAD) {
        return; 
    }
    
    velX = 0.0f; 

    static float decisionTimer = 0;
    decisionTimer += dt;
    
    int distance = destRect.x - playerX;
    
    if (std::abs(distance) > CHASE_THRESHOLD) {
        dir = (distance > 0) ? LEFT : RIGHT;
        velX = (dir == LEFT) ? -stats.ms : stats.ms;
        setState(State::RUN);
        return;
    } 
    
    else if (std::abs(distance) < STOP_THRESHOLD) {
        velX = 0;
        setState(State::IDLE);
    } 
    
    else {
        dir = (distance > 0) ? LEFT : RIGHT;
        velX = (dir == LEFT) ? -stats.ms : stats.ms;
        setState(State::RUN);
    }

    if (stats.meter == 100) {
        setState(State::SPECIALATTACK);
        velX = 0;
        stats.meter = 0;
        invulnerabilityTimer = 1.0f;
        
    }
    
    if (decisionTimer >= 0.3f && (currentState == State::IDLE || currentState == State::RUN)) {
        decisionTimer = 0;
        int action = rand() % 100;
        
        if (action < 80 && std::abs(distance) < ATTACK_RANGE) {
            setState(State::ATTACK);
            velX = 0; 
        }
        else if (action >= 80 && action < 100 && std::abs(distance) < ATTACK_RANGE) {
            setState(State::DEFEND);
            velX = 0; 
            defendTimer = 0.0f;
        }
    }

}

const int HITBOX_WIDTH = 20;
const int HITBOX_HEIGHT = 50;
const int HITBOX_Y_OFFSET = 100;
const int SPRITE_WIDTH = 480;

SDL_Rect Demon::getHitbox() {
    if (currentState == State::SPECIALATTACK) {
        if (currentFrame >= 9 && currentFrame <= 11) {
            const int LANDING_HITBOX_W = 200;
            const int LANDING_HITBOX_H = 50;

            int hitboxX = destRect.x + (SPRITE_WIDTH / 2) - (LANDING_HITBOX_W / 2);
            int hitboxY = destRect.y + SPRITE_WIDTH - LANDING_HITBOX_H;
            return {hitboxX, hitboxY, LANDING_HITBOX_W, LANDING_HITBOX_H};
        }
    }
    if (currentState == State::ATTACK || currentState == State::COMBO) {
        if (currentFrame >= 3 && currentFrame <= 5) {
            int hitboxX;
            if (dir == Direction::RIGHT) {
                hitboxX = destRect.x + SPRITE_WIDTH;
            } else {
                hitboxX = destRect.x - 200;
            }

            return {hitboxX, destRect.y + HITBOX_Y_OFFSET, HITBOX_WIDTH, HITBOX_HEIGHT};
        }
    }
    return {0, 0, 0, 0};
}

const float MAX_DEFEND_DURATION = 1.0f;

void Demon::update(float dt) {
    AICharacter::update(dt);  
    const int floorY = -95;
    if (destRect.y >= floorY) {
        destRect.y = floorY;
        velY = 0.0f;

        if (currentState == State::JUMP) {
            currentFrame = State::IDLE;
        }
        isGrounded = true;
        didDash = false;
    }
    
    if (currentState == State::DEFEND) {
        defendTimer += dt;
        if (defendTimer >= MAX_DEFEND_DURATION) {
            setState(State::IDLE); 
            defendTimer = 0.0f; 
            return; 
        }
    }

    if (stats.currHp < 200 && !isTransformed) {
        setState(State::TRANSFORM);
        isTransformed = true;
        g_isPlayerInputLocked = true;
        velX = 0;
        stats.meter = 100;
        return;
    }

    switch (currentState) {
        case State::IDLE:
            currentTexture = isTransformed ? texIdleF : texIdle;
            maxFrames = 6;
            switchTime = 0.1f; 
            break;

        case State::RUN:
            currentTexture = isTransformed ? texRunF : texRun;
            maxFrames = 8;
            switchTime = 0.08f;
            break;

        case State::ATTACK:
        switch (attackComboStep) {
            case 1:
                currentTexture = isTransformed ? texAtk1F : texAtk1;
                maxFrames = 7;
                break;
            case 2:
                currentTexture = isTransformed ? texAtk2F : texAtk2;
                maxFrames = 5;
                break;
            case 3:
                currentTexture = isTransformed ? texAtk3F : texAtk3;
                maxFrames = 7;
                break;
            }
            switchTime = 0.05f;
            break;
            
        case State::DEFEND:
            currentTexture = texDefend;
            maxFrames = 3;
            switchTime = 0.15f;
            break;

        case State::SPECIALATTACK:
            currentTexture = isTransformed ? texJumpAttackF : texJumpAttack;
            maxFrames = 12;
            switchTime = 0.15f;       
            break;
            
        case State::HURT:
            currentTexture = isTransformed ? texHurtF : texHurt;
            maxFrames = 4;
            switchTime = 0.05f;
            break;

        case State::TRANSFORM:
            currentTexture = texShout;
            maxFrames = 17;
            switchTime = 0.2f;
            break;
        
        case State::DEAD:
            g_isPlayerInputLocked = true;
            velX = 0;
            currentTexture = texDeath;
            maxFrames = 26;
            switchTime = 0.15f;
            break;
        default:
            break; 
    }
    if (currentState == State::SPECIALATTACK) {
        stats.atk = 40;
    } else if (isTransformed) {
        stats.atk = 20;
    } else {
        stats.atk = 10;
    }
}

void Demon::render(SDL_Renderer* renderer) {
    Character::render(renderer);
}

void Demon::incrementMeter() {
    if (meterTimer > 0.0f) {
        return;
    }
    if (stats.meter < 100) {
        stats.meter += 25;
        if (stats.meter > 100) stats.meter = 100;
        meterTimer = MAX_METER_TIME;
        return;
    } 
}