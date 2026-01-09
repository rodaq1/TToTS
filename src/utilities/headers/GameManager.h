#pragma once

#include <SDL2/SDL_video.h>
#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

#include "../../GlobalFlags.h"
#include "../../characters/headers/Character.h"
#include "../../characters/headers/Kanyo.h"
#include "../../characters/enemies/headers/AICharacter.h"
#include "../../characters/enemies/headers/Demon.h"
#include "../../characters/enemies/headers/Executioner.h"
#include "../../characters/enemies/headers/Wolf.h"


enum GameState {
    MENU,
    FIGHTING,
    GAMEOVER,
    PAUSED
};

struct LevelData {
    std::string name;
    std::string texPath;
    int enemyType;
};

enum GameResult {
  VICTORY,
  DEFEAT,
  DRAW
};

const std::vector<LevelData> LEVELS = {
{"Demon Samurai", "../textures/background.png", 0},
{"Executioner", "../textures/background_ALT.png", 1},
{"Wolf Samurai", "../textures/background_ALT.png", 2}
};

class GameManager {
private:
    const int HP_BAR_WIDTH = SCREEN_WIDTH / 2 - 200;
    const int HP_BAR_HEIGHT = 80;
    const int P1_HP_BAR_X = 25;
    const int HP_BAR_Y = 15;

    const int E_HP_BAR_X = SCREEN_WIDTH - HP_BAR_WIDTH - 20;
    const int E_METER_BAR_X = E_HP_BAR_X + 250;

    const int METER_BAR_Y = HP_BAR_Y + HP_BAR_HEIGHT + 10;
    const int METER_BAR_HEIGHT = 10;
    const int P1_METER_BAR_X = P1_HP_BAR_X;
    const int METER_BAR_WIDTH = HP_BAR_WIDTH - 250;


    const float KNOCKBACK_FORCE = 400.0f;

    const float MAX_TIME = 90.0f;
    float roundTimer = MAX_TIME;
    bool isTimeUp = false;


public:

    int currentLevelIndex = 0;
    bool isRunning = true;

    GameState currentState;

    GameManager();

    TTF_Font *gameFont;
    TTF_Font *menuFont;

    SDL_Renderer *renderer;
    SDL_Window *window;

    SDL_Texture *background;
    SDL_Rect backgroundDestRect;

    Kanyo* player1;
    AICharacter* enemy;

    SDL_Rect playerHit;
    SDL_Rect playerHurt;
    SDL_Rect enemyHit;
    SDL_Rect enemyHurt;

    SDL_Event event;

    GameResult gameResult;

    Uint64 lastTime = SDL_GetPerformanceCounter();
    double dt = 0.0;

    void renderText(TTF_Font *font, const std::string &text,
                    int x, int y, SDL_Color color);
    void renderMenu(TTF_Font *optionFont);
    void renderGame();
    void renderGameOverMenu(GameResult gameResult);
    void renderPauseMenu();
    void renderTimer(TTF_Font *font, float time);
    void eventHandler();
    void gameSetup();
    void gameCleanup();
    void gameManager();
    void appCleanup();
};