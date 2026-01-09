#include "headers/Wolf.h"
#include "headers/AICharacter.h"
#include <cstdlib>
#include <cmath> 

const float JUMP_VELOCITY = -1500.0f; 

Wolf::Wolf(SDL_Renderer* renderer, int x, int y) 
    : AICharacter(renderer, x, y, "Wolf", 200, 20, 0, 192, 58, 8) {
    
    texAtk1 = loadTexture(renderer, "../textures/enemies/Wolf/ATTACK 1.png");
    texAtk2 = loadTexture(renderer, "../textures/enemies/Wolf/ATTACK 2.png");
    texAtk3 = loadTexture(renderer, "../textures/enemies/Wolf/ATTACK 3.png");
    texDeath = loadTexture(renderer, "../textures/enemies/Wolf/DEATH.png");
    texJump = loadTexture(renderer, "../textures/enemies/Wolf/JUMP.png");
    texHurt = loadTexture(renderer, "../textures/enemies/Wolf/HURT.png");
    texIdle = loadTexture(renderer, "../textures/enemies/Wolf/IDLE.png");
    texRun = loadTexture(renderer, "../textures/enemies/Wolf/RUN.png");
    texDash = loadTexture(renderer, "../textures/enemies/Wolf/DASH ATTACK.png");

    currentFrame = 0; 
    animationTimer = 0.0f;

    currentState = State::IDLE; 
    
    currentTexture = texIdle;
    dir = LEFT;

    MAX_INVULNERABILITY_TIME = 0.8f; 
    invulnerabilityTimer = 0.0f;

    stats.ms = 300.0f;
    
    isGrounded = true; 
    velY = 0.0f;
}

Wolf::~Wolf() {
    SDL_DestroyTexture(texAtk1);
    SDL_DestroyTexture(texAtk2);
    SDL_DestroyTexture(texAtk3);
    SDL_DestroyTexture(texDeath);
    SDL_DestroyTexture(texHurt);
    SDL_DestroyTexture(texIdle);
    SDL_DestroyTexture(texRun);
    SDL_DestroyTexture(texDash);
    SDL_DestroyTexture(texJump); 
}


void Wolf::takeDmg(int damage) {
    
    if (invulnerabilityTimer > 0.0f || currentState == State::DEAD) {
        return; 
    }
    
    stats.currHp -= damage; 

    if (stats.currHp <= 0) {
        setState(State::DEAD);
    } else {
        setState(State::HURT);
        invulnerabilityTimer = MAX_INVULNERABILITY_TIME;
        currentFrame = 0; 
    }
}


const int CHASE_THRESHOLD = 700; 
const int STOP_THRESHOLD = 100;   
const int ATTACK_RANGE = 100;

void Wolf::decideAction(float dt, int playerX) {
    if (currentState == State::ATTACK || currentState == State::HURT ||
        currentState == State::SPECIALATTACK || currentState == State::DEFEND ||
        currentState == State::DASH || currentState == State::TRANSFORM || currentState == State::DEAD || currentState == State::JUMP) {
        return; 
    }
    
    velX = 0.0f; 

    static float decisionTimer = 0;
    decisionTimer += dt;
    
    int wolfCenterX = destRect.x - 100;
    int distance = wolfCenterX - playerX;
    
    dir = (distance > 0) ? RIGHT : LEFT; 

    if (std::abs(distance) > CHASE_THRESHOLD) {
        
        velX = (dir == RIGHT) ? -stats.ms : stats.ms;
        setState(State::RUN);
        return;
    } 
    
    else if (std::abs(distance) < STOP_THRESHOLD) {
        velX = 0;
        setState(State::IDLE);
    }
    
    else {
        velX = (dir == RIGHT) ? -stats.ms : stats.ms;
        setState(State::RUN);
    }
    
    if (stats.meter == 100) {
        setState(State::SPECIALATTACK);
        velX = 0;
        stats.meter = 0;
        invulnerabilityTimer = 1.0f;
    }

    if (decisionTimer >= 0.8f && currentState == State::IDLE) {
        decisionTimer = 0;
        int action = rand() % 100; 

        if (action < 100 && std::abs(distance) < ATTACK_RANGE) {
            setState(State::ATTACK);
            velX = 0; 
        }
    }
}

void Wolf::update(float dt) {
    AICharacter::update(dt); 

    if (invulnerabilityTimer > 0.0f) {
        invulnerabilityTimer -= dt;
        if (invulnerabilityTimer < 0.0f) {
            invulnerabilityTimer = 0.0f;
        }
    }
    const int ground = 450;
    if (destRect.y >= ground) {
        destRect.y = ground;
        velY = 0.0f;

        if (currentState == State::JUMP) {
            setState(State::IDLE);
        }
        isGrounded = true;
        didDash = false;
    }

    switch (currentState) {
        case State::IDLE:
            currentTexture = texIdle;
            maxFrames = 6;
            switchTime = 0.1f;
            break;
        case State::RUN:
            currentTexture = texRun;
            maxFrames = 6;
            switchTime = 0.05f;
            break;
        case State::ATTACK:
        { 
            int currentMaxFrames = 0;
            switch (attackComboStep) {
                case 1:
                    currentTexture = texAtk1;
                    maxFrames = 6;
                    currentMaxFrames = 6;
                    break;
                case 2:
                    currentTexture = texAtk2;
                    maxFrames = 4;
                    currentMaxFrames = 4;
                    break;
                case 3:
                    currentTexture = texAtk3;
                    maxFrames = 5;
                    currentMaxFrames = 5;
                    break;
                }
            switchTime = 0.05f;

            if (currentFrame >= currentMaxFrames) {
                setState(State::IDLE);
            }
            break;
        }
        case State::HURT:
            currentTexture = texHurt;
            maxFrames = 6;
            switchTime = 0.03f;
            
            if (currentFrame >= maxFrames - 1) {
                setState(State::IDLE);
            }
            break;
        case State::SPECIALATTACK:
            currentTexture = texDash;
            maxFrames = 12;
            switchTime = 0.1f;
            
            if (currentFrame >= maxFrames - 1) {
                setState(State::IDLE);
            }
            break;
        case State::JUMP:
            currentTexture = texJump;
            maxFrames = 3;
            switchTime = 0.1f; 
            
            if (velY < 0) { 
                currentFrame = 1;
            } else if (velY > 0) { 
                currentFrame = 2; 
            } else {
                currentFrame = 0;
            }

            if (isGrounded) {
                setState(State::IDLE);
            }
            break;
        case State::DEAD:
            currentTexture = texDeath;
            maxFrames = 8;
            switchTime = 0.15f;
            
            if (currentFrame >= maxFrames - 1) {
                currentFrame = maxFrames - 1;
                animationTimer = 0.0f;
            }
            break;
        default:
            break;
        }

    if (currentState == State::SPECIALATTACK) {
        stats.atk = 40;
    } else {
        stats.atk = 20;
    }
}

const int SPRITE_WIDTH = 640;
const int HITBOX_WIDTH = 20;
const int HITBOX_HEIGHT = 50;
const int HITBOX_Y_OFFSET = 50;

const int WOLF_HURTBOX_WIDTH = 640; 
const int WOLF_HURTBOX_HEIGHT = 350; 
const int WOLF_HURTBOX_X_OFFSET = 170; 
const int WOLF_HURTBOX_Y_OFFSET = 500; 

const int PLAYER_HITBOX_Y_HACK = -1025;

SDL_Rect Wolf::getHitbox() {
    
    if (currentState == State::SPECIALATTACK) {
        
        if (currentFrame >= 7 && currentFrame <= 9) {
            const int LANDING_HITBOX_W = 200;
            const int LANDING_HITBOX_H = 50;

            int hitboxX = destRect.x + (SPRITE_WIDTH / 2) - (LANDING_HITBOX_W / 2);
            int hitboxY = destRect.y + SPRITE_WIDTH - LANDING_HITBOX_H + PLAYER_HITBOX_Y_HACK; 
            return {hitboxX, hitboxY, LANDING_HITBOX_W, LANDING_HITBOX_H};
        }
    }
    if (currentState == State::ATTACK || currentState == State::COMBO) {
        
        if (currentFrame >= 2 && currentFrame <= 4) {
            int hitboxX;
            int hitboxY;

            if (dir == Direction::LEFT) {  
                hitboxX = destRect.x - HITBOX_WIDTH; 
            } else { 
                
                hitboxX = destRect.x + WOLF_HURTBOX_X_OFFSET + HITBOX_WIDTH; 
            }

            hitboxY = destRect.y + WOLF_HURTBOX_Y_OFFSET + PLAYER_HITBOX_Y_HACK;
            return {hitboxX, hitboxY - 30, HITBOX_WIDTH, HITBOX_HEIGHT};
        }
    }
    return {0, 0, 0, 0};
}

SDL_Rect Wolf::getHurtbox() {
    
    SDL_Rect hurtbox = {
        destRect.x, 
        destRect.y + WOLF_HURTBOX_Y_OFFSET, 
        WOLF_HURTBOX_WIDTH,                 
        WOLF_HURTBOX_HEIGHT
    };
    
    
    hurtbox.y += PLAYER_HITBOX_Y_HACK; 


    if (currentState == State::JUMP) {
        
        hurtbox.x = destRect.x + destRect.w / 4; 
        hurtbox.w = destRect.w / 2;              
        hurtbox.y -= destRect.h / 2;
        hurtbox.h = destRect.h / 2;
    }
    

    return hurtbox;
}

void Wolf::render(SDL_Renderer* renderer) {
    if (dir == RIGHT) {
        SDL_RenderCopy(renderer, currentTexture, &srcRect, &destRect);
    } else if (dir == LEFT)
    {
        SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &destRect, 0.0f, NULL, SDL_FLIP_HORIZONTAL);
    }
}

void Wolf::incrementMeter() {
    if (meterTimer > 0.0f) {
        return;
    }
    if (stats.meter < 100) {
        stats.meter += 34;
        if (stats.meter > 100) stats.meter = 100;
        meterTimer = MAX_METER_TIME;
        return;
    } 
}