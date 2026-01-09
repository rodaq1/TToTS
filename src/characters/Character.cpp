#include "headers/Character.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <cstddef>
#include "../GlobalFlags.h"

Character::Character(std::string name, int hp, int atk, int def, int x, int y, int frameWidth, int frameHeight, int scale) : x(x), y(y),
                    stats{hp, hp, atk, def, 0, 400.0f}, 
                    name(name), attackComboStep(1), comboTimer(0.0f), dashMovement(20.0f), frameWidth(frameWidth), frameHeight(frameHeight), scale(scale) {

    srcRect = {0, 0, frameWidth, frameHeight};
    destRect = {x, y, frameWidth * scale, frameHeight * scale};

    currentFrame = 0;
    animationTimer = 0.0f;

}

void Character::update(float dt) {
    comboTimer += dt;

    if (invulnerabilityTimer > 0.0f) {

        invulnerabilityTimer -= dt;
    }

    if (meterTimer > 0.0f) {
        meterTimer -= dt;
    }
 
    
    animationTimer += dt;
    if (animationTimer >= switchTime)
    {
        animationTimer = 0;
        if (currentState == State::DEAD) {
            if (currentFrame >= maxFrames - 1) {
                currentFrame = maxFrames - 1;
                return;
            } else {
                currentFrame++;
            }
        } else {
            currentFrame++;
            if (currentFrame >= maxFrames) {
                currentFrame = 0;
                if (currentState == State::ATTACK) {
                    if (attackComboStep < 3 && comboTimer < comboWindow) {
                        comboTimer = 0.0f;
                        attackComboStep++;
                        setState(State::IDLE);
                    } else if (attackComboStep >= 3 || comboTimer > comboWindow) {
                        comboTimer = 0.0f;
                        attackComboStep = 1;
                        setState(State::IDLE);
                    }
                } 
                if (currentState == State::DASH) {
                    setState(IDLE);
                }
                if (currentState == State::SPECIALATTACK) {
                    setState(IDLE);
                }
                if (currentState == State::HURT) {
                    setState(IDLE);
                }
                if (currentState == State::TRANSFORM) {
                    setState(IDLE);
                    g_isPlayerInputLocked = false;
                } 
                if (currentState == State::COMBO) {
                    setState(IDLE);
                }
            } 
        }
    }
    srcRect.x = currentFrame * frameWidth;

    destRect.x += static_cast<int>(velX * dt);

    velY += gravity * dt;
    destRect.y += static_cast<int>(velY * dt);

    if (currentState == State::DASH) {
        if (currentFrame < maxFrames) {
            if (dir == Direction::RIGHT) {
                destRect.x += static_cast<int>(dashMovement);
            } else {
                destRect.x -= static_cast<int>(dashMovement);
            }
        }
    }
}

void Character::takeDmg(int amt) {

    if (invulnerabilityTimer > 0.0f ) {
        return;
    }
    if (stats.currHp > 0 && currentState != State::DEAD) {
        int finalDamage = amt;
        if (currentState == State::DEFEND) {
            finalDamage -= stats.def;
        }
        if (finalDamage < 1) finalDamage = 1;

        stats.currHp -= finalDamage;

        invulnerabilityTimer = MAX_INVULNERABILITY_TIME;
    
        if (stats.currHp < 0) stats.currHp = 0;

        if (stats.currHp > 0) {
            if (currentState != State::ATTACK) {
                if (currentState == State::HURT) {
                    setState(State::IDLE);
                }
                setState(State::HURT);
            }
        } else {
            setState(State::DEAD);
            g_isPlayerInputLocked = true;
        }

    }
}

const int HITBOX_WIDTH = 20;
const int HITBOX_HEIGHT = 50;
const int HITBOX_Y_OFFSET = 100;
const int SPRITE_WIDTH = 480;

SDL_Rect Character::getHitbox() {
    if (currentState == State::SPECIALATTACK) {
        if (currentFrame >= 9 && currentFrame <= 11) {
            const int LANDING_HITBOX_W = 20000;
            const int LANDING_HITBOX_H = 20000;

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

SDL_Rect Character::getHurtbox() {
    const int HURTBOX_Y_OFFSET_GROUND = 20; 
    const int HURT_HEIGHT_GROUND = SPRITE_WIDTH - 20;
    

    SDL_Rect hurtbox = {
        destRect.x, 
        destRect.y + HURTBOX_Y_OFFSET_GROUND,
        480,         
        HURT_HEIGHT_GROUND
    };

    if (currentState == State::JUMP && !executioner) {
        hurtbox.x = destRect.x + destRect.w / 4; 
        hurtbox.w = destRect.w / 2;              
        hurtbox.y -= destRect.h / 2;
        hurtbox.h = destRect.h / 2;
    }

    return hurtbox;
}
 
void Character::incrementMeter() {}

void Character::render(SDL_Renderer *renderer) {
    if (dir == RIGHT) {
        SDL_RenderCopy(renderer, currentTexture, &srcRect, &destRect);
    } else if (dir == LEFT)
    {
        SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &destRect, 0.0f, NULL, SDL_FLIP_HORIZONTAL);
    }
}

void Character::setState(State s)
{
    if (currentState == s) return;
    currentState = s;
    currentFrame = 0;
    animationTimer = 0.0f;
}

void Character::renderBar(SDL_Renderer* renderer, int x, int y, int barW, int h, int r, int g, int b) {
    SDL_Rect fillRect = {x, y, barW, h};
    SDL_SetRenderDrawColor(renderer, r, g, b, 255); 
    SDL_RenderFillRect(renderer, &fillRect);
}

void Character::renderStatusBars(SDL_Renderer* renderer, 
                                 int hpX, int hpY, int hpW, int hpH,
                                 int meterX, int meterY, int meterW, int meterH, Direction dir) {
    
    float hpPercent = (float)stats.currHp / stats.maxHp;
    int greenWidth = (int)(hpPercent * hpW);
    int redWidth = hpW - greenWidth;
    int redX = hpX + greenWidth;

    renderBar(renderer, redX, hpY, redWidth, hpH, 172, 32, 32);
    renderBar(renderer, hpX, hpY, greenWidth, hpH, 0, 255, 0);

    float meterPercent = (float)stats.meter / 100;
    int filledWidth = (int)(meterPercent * meterW);

    renderBar(renderer, meterX, meterY, meterW, meterH, 50, 50, 50); 
    renderBar(renderer, meterX, meterY, filledWidth, meterH, 0, 150, 255);

    
    if (dir == Direction::LEFT) {
        SDL_Texture* borderTex = IMG_LoadTexture(renderer, "../textures/healthbar_red.png");
        SDL_Rect srcRectBorder = {0, 0, 963, 150};

        SDL_Rect dstRectCombinedBorder = {
            -175, 
            -19, 
            900, 
            150
        };
        SDL_RenderCopy(renderer, borderTex, &srcRectBorder, &dstRectCombinedBorder);
    } else if (dir == Direction::RIGHT) {
        SDL_Texture* borderTex = IMG_LoadTexture(renderer, "../textures/healthbar_green.png");
        SDL_Rect srcRectBorder = {0, 0, 963, 150};

        SDL_Rect dstRectCombinedBorder = {
            880,
            -18,
            900,
            150
        };
        SDL_RenderCopyEx(renderer, borderTex, &srcRectBorder, &dstRectCombinedBorder, 0, NULL, SDL_FLIP_HORIZONTAL);
    }
}

void Character::handleContinuousInput(const Uint8 *state) {
    if (g_isPlayerInputLocked) {
        velX = 0.0f;
        if (currentState != State::IDLE && currentState != State::DEAD) {
            setState(State::IDLE);
        }
        return;
    }
    velX = 0.0f;
    if ((state[SDL_SCANCODE_A] || state[SDL_SCANCODE_D]) && currentState != State::DASH && currentState != State::COMBO && currentState != State::ATTACK && currentState != State::HURT && currentState != State::SPECIALATTACK) {
        
        if (state[SDL_SCANCODE_A]) {
            if (destRect.x > -500) {
                velX = -stats.ms;
                dir = Direction::LEFT;
            } else {
                velX = 0.0f; 
            }
        } 
        else if (state[SDL_SCANCODE_D]) {
            if (destRect.x < 2100 - destRect.w) {
                velX = stats.ms;
                dir = Direction::RIGHT;
            } else {
                velX = 0.0f; 
            }
        }
        
    } else {
        velX = 0.0f;
    }

    if (currentState != State::ATTACK && currentState != State::HURT && currentState != State::COMBO && currentState != State::JUMP && currentState != State::DASH && currentState != State::SPECIALATTACK && currentState != State::DEFEND) {
        if (velX != 0.0f) {
            currentState = State::RUN;
        } else {
            currentState = State::IDLE;
        }
    }

    if (state[SDL_SCANCODE_L]) {
        currentState = State::DEFEND;
    }
    if (currentState == State::DEFEND && !state[SDL_SCANCODE_L]) {
        currentState = State::IDLE;
    }
}

void Character::handleEventInput(const SDL_Event &event) {
    if (g_isPlayerInputLocked) {
        velX = 0.0f;
        if (currentState != State::IDLE  && currentState != State::DEAD) {
            setState(State::IDLE);
        }
        return;
    }
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_k && isGrounded) {
            if (currentState != State::ATTACK && currentState != State::HURT && currentState != State::SPECIALATTACK && currentState != State::DEFEND) {
                currentState = State::ATTACK;
                currentFrame = 0;
            }
        }
        if (event.key.keysym.sym == SDLK_SPACE && currentState != State::SPECIALATTACK) {
            if (isGrounded) {
                currentState = State::JUMP;
                isGrounded = false;
                velY = jumpVel;
                currentFrame = 0;
            }
        }
        if (event.key.keysym.sym == SDLK_s && currentState != State::SPECIALATTACK && currentState != State::DEFEND && !isGrounded && !didDash) {
            currentState = State::DASH;
            didDash = true;
            currentFrame = 0;
        }

        if (event.key.keysym.sym == SDLK_k && !isGrounded && currentState == State::DASH) {
            currentState = State::COMBO;
            currentFrame = 0;
        }

        if (event.key.keysym.sym == SDLK_p && stats.meter == 100) {
            currentState = State::SPECIALATTACK;
            invulnerabilityTimer = 2.0f;
            stats.meter = 0;
            currentFrame = 0;
        }

    }
}

void Character::resetStats() {
    stats.currHp = stats.maxHp;
    stats.meter = 0;
    setState(IDLE);
}

SDL_Texture *Character::loadTexture(SDL_Renderer *r, const char *path) {
    SDL_Surface *s = IMG_Load(path);
    if (!s)
        return nullptr;

    SDL_Surface *o = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(s);
    if (!o)
        return nullptr;

    SDL_Texture *t = SDL_CreateTextureFromSurface(r, o);
    SDL_FreeSurface(o);
    if (!t)
        return nullptr;

    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    return t;
}
