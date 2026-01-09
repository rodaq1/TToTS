#include "headers/Executioner.h"
#include "headers/AICharacter.h"

Executioner::Executioner(SDL_Renderer* renderer, int x, int y) : AICharacter(renderer, x, y, "Executioner", 600, 30, 0, 130, 80, 13) {
    texAtk1 = loadTexture(renderer, "../textures/enemies/Executioner/ATTACK 1.png");
    texAtk2 = loadTexture(renderer, "../textures/enemies/Executioner/ATTACK 2.png");
    texDeath = loadTexture(renderer, "../textures/enemies/Executioner/DEATH.png");
    texHurt = loadTexture(renderer, "../textures/enemies/Executioner/HURT.png");
    texIdle = loadTexture(renderer, "../textures/enemies/Executioner/IDLE.png");
    texRun = loadTexture(renderer, "../textures/enemies/Executioner/WALK.png");

    currentFrame = 1;
    animationTimer = 0.0f;

    currentState = IDLE;

    currentTexture = texIdle;
    dir = LEFT;

    MAX_INVULNERABILITY_TIME = 0.8f;

    stats.ms = 250.0f;
}

Executioner::~Executioner() {
    SDL_DestroyTexture(texAtk1);
    SDL_DestroyTexture(texAtk2);
    SDL_DestroyTexture(texDeath);
    SDL_DestroyTexture(texHurt);
    SDL_DestroyTexture(texIdle);
    SDL_DestroyTexture(texRun);
}

const int CHASE_THRESHOLD = 700; 
const int STOP_THRESHOLD = 50;   
const int ATTACK_RANGE = 400;

void Executioner::decideAction(float dt, int playerX) {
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
        dir = (distance > 0) ? RIGHT : LEFT;
        velX = (dir == RIGHT) ? -stats.ms : stats.ms;
        setState(State::RUN);
        return;
    } 
    
    else if (std::abs(distance) < STOP_THRESHOLD) {
        velX = 0;
        setState(State::IDLE);
    } 
    
    else {
        dir = (distance > 0) ? RIGHT : LEFT;
        velX = (dir == RIGHT) ? -stats.ms : stats.ms;
        setState(State::RUN);
    }

    if (stats.meter == 100) {
        setState(State::SPECIALATTACK);
        velX = 0;
        stats.meter = 0;
        invulnerabilityTimer = 1.0f;
    }
    
    if (decisionTimer >= 0.4f && (currentState == State::IDLE || currentState == State::RUN)) {
        decisionTimer = 0;
        if (std::abs(distance) < ATTACK_RANGE) {
            setState(State::ATTACK);
            velX = 0; 
        }
    }
}
const int SPRITE_WIDTH = 624;
const int HITBOX_WIDTH = 100;
const int HITBOX_HEIGHT = 1000;
const int HITBOX_Y_OFFSET = 1;
SDL_Rect Executioner::getHitbox() {
    if (currentState == State::SPECIALATTACK) {
        if (currentFrame >= 3 && currentFrame <= 4) {
            int hitboxX;
            if (dir == Direction::LEFT) {
                hitboxX = destRect.x + SPRITE_WIDTH;
            } else {
                hitboxX = destRect.x - 200;
            }
            return {hitboxX, destRect.y + HITBOX_Y_OFFSET, HITBOX_WIDTH, HITBOX_HEIGHT};
        }
    }
    if (currentState == State::ATTACK || currentState == State::COMBO) {
        if (currentFrame >= 8 && currentFrame <= 9) {
            int hitboxX;
            if (dir == Direction::LEFT) {
                hitboxX = destRect.x + SPRITE_WIDTH - 100;
            } else {
                hitboxX = destRect.x - 200;
            }
            return {hitboxX, destRect.y + HITBOX_Y_OFFSET, HITBOX_WIDTH, HITBOX_HEIGHT};
        }
    }
    return {0, 0, 0, 0};
}

SDL_Rect Executioner::getHurtbox() {
    const int HURTBOX_Y_OFFSET_GROUND = 20; 
    const int HURT_HEIGHT_GROUND = SPRITE_WIDTH + 20;
    

    SDL_Rect hurtbox = {
        destRect.x + 100, 
        destRect.y + HURTBOX_Y_OFFSET_GROUND,
        624,         
        HURT_HEIGHT_GROUND
    };

    return hurtbox;
}

void Executioner::update(float dt) {
    AICharacter::update(dt);
    const int floorY = -120;
    if (destRect.y >= floorY) {
        destRect.y = floorY;
        velY = 0.0f;

        if (currentState == State::JUMP) {
            currentFrame = State::IDLE;
        }
        isGrounded = true;
        didDash = false;
    }

    switch (currentState) {
        case State::IDLE:
            currentTexture = texIdle;
            maxFrames = 12;
            switchTime = 0.1f;
            break;
        case State::RUN:
            currentTexture = texRun;
            maxFrames = 12;
            switchTime = 0.05f;
            break;
        case State::ATTACK:
            currentTexture = texAtk1;
            maxFrames = 11;
            switchTime = 0.1f;
            break;
        case State::HURT:
            currentTexture = texHurt;
            maxFrames = 6;
            switchTime = 0.03f;
            break;
        case State::SPECIALATTACK:
            currentTexture = texAtk2;
            maxFrames = 9;
            switchTime = 0.1f;
            break;
        case State::DEAD:
            currentTexture = texDeath;
            maxFrames = 11;
            switchTime = 0.3f;
        default:
            break;
        }
}

void Executioner::render(SDL_Renderer* renderer) {
    if (dir == RIGHT) {
        SDL_RenderCopy(renderer, currentTexture, &srcRect, &destRect);
    } else if (dir == LEFT)
    {
        SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &destRect, 0.0f, NULL, SDL_FLIP_HORIZONTAL);
    }
}

void Executioner::incrementMeter() {
    if (meterTimer > 0.0f) {
        return;
    }
    if (stats.meter < 100) {
        stats.meter += 50;
        if (stats.meter > 100) stats.meter = 100;
        meterTimer = MAX_METER_TIME;
        return;
    } 
}