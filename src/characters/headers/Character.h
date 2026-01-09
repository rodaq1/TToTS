#pragma once

#include <string>
#include <vector>
#include <SDL2/SDL.h>

//default template pre charactery

enum State {
    IDLE,
    RUN, 
    ATTACK,
    HURT,
    JUMP,
    DASH,
    SPECIALATTACK,
    DEFEND,
    DEAD,
    TRANSFORM,
    COMBO
};

enum Direction {
    RIGHT,
    LEFT
};

struct Stats {
    int maxHp;
    int currHp;
    int atk;
    int def;
    int meter;
    float ms;
};

struct Buff {
    int id;
    float duration;
    float magnitude;
};

class Character {
protected:
    
    bool isGrounded;
    bool didDash;

    int x;
    int y;

    const float jumpVel = -2000.0f;
    const float gravity = 6000.0f;

    const float dashDistance = 250.0f;


    Stats stats;
    State currentState;
    
    std::vector<Buff> buffs;

    std::string name;

    SDL_Texture* currentTexture;

    SDL_Rect srcRect;
    SDL_Rect destRect;

    
    int currentFrame;
    int maxFrames;

    Direction dir;

    float animationTimer;
    float switchTime;

    int attackComboStep;
    float comboTimer;
    const float comboWindow = 1.0f;

    float invulnerabilityTimer;
    float MAX_INVULNERABILITY_TIME = 0.5f;

    float meterTimer = 0.0f;
    const float MAX_METER_TIME = 0.5f;

    float dashMovement;

    void renderBar(SDL_Renderer* renderer, int x, int y, int barW, int h, int r, int g, int b);
    int frameWidth;
    int frameHeight;
    int scale;

public:
    float velX;
    float velY;
    bool executioner = false;
    Character(std::string name, int hp, int atk, int def, int x, int y, int frameWidth, int frameHeight, int scale);
    
    virtual ~Character() = default;

    int getDestRectX() {
        return destRect.x;
    }

    virtual SDL_Rect getHitbox();
    virtual SDL_Rect getHurtbox();

    void setDestRectX(int val) {
        destRect.x = val;
    }
    void setDestRectY(int val) {
        destRect.y = val;
    }

    void setState (State s);


    void resetStats();

    int getCurrentFrame() {
        return currentFrame;
    }

    int getMaxFrames() {
        return maxFrames;
    }
    virtual void update(float dt);
    virtual void render(SDL_Renderer* renderer);
    void renderStatusBars(SDL_Renderer* renderer, 
                          int hpX, int hpY, int hpW, int hpH,
                          int meterX, int meterY, int meterW, int meterH, Direction dir);
    virtual void handleContinuousInput(const Uint8 *state);
    virtual void handleEventInput(const SDL_Event& event);

    virtual void incrementMeter();

    virtual void takeDmg(int amt);
    State getState() {return currentState;}

    const Stats& getStats() const { return stats; };

    void addBuff(int id, float duration, float strenght);

    SDL_Texture* loadTexture(SDL_Renderer* r, const char* path);

};
