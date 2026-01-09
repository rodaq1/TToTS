#include "../GlobalFlags.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <cstddef>
#include <iostream>
#include "headers/GameManager.h"


void GameManager::renderText(TTF_Font *font, const std::string &text, int x, int y, SDL_Color color) {
  SDL_Surface *surf = TTF_RenderText_Solid(font, text.c_str(), color);
  if (!surf) {
    std::cerr << "TTF error: " << TTF_GetError() << std::endl;
    return;
  }

  SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
  if (!tex) {
    std::cerr << "SDL_CreateTextureFromSurface error: " << SDL_GetError()
              << std::endl;
    SDL_FreeSurface(surf);
    return;
  }

  SDL_SetTextureAlphaMod(tex, 255);
  SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);

  SDL_Rect dst = {x - (surf->w / 2), y, surf->w, surf->h};

  SDL_RenderCopy(renderer, tex, NULL, &dst);

  SDL_DestroyTexture(tex);
  SDL_FreeSurface(surf);
}

void GameManager::renderTimer(TTF_Font *font, float time) {
  int displayTime = (int)std::ceil(time);
  std::string text = std::to_string(displayTime);
  SDL_Color color = {255, 255, 255, 255};

  renderText(font, text, SCREEN_WIDTH / 2, 10, color);
}

void GameManager::renderMenu(TTF_Font *optionFont) {
  SDL_DestroyTexture(background);
  background = IMG_LoadTexture(renderer, "../textures/bg_mainmenu.png");
  backgroundDestRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
  int arrowX = 380;
  int arrowY = 0;
  if (currentLevelIndex == 0) {
    arrowY = 395;
  } else if (currentLevelIndex == 1) {
    arrowY = 565;
  } else if (currentLevelIndex == 2) {
    arrowY = 745;
  }
  SDL_Texture* arrow = IMG_LoadTexture(renderer, "../textures/arrow.png");
  SDL_Rect arrowSrcRect = {0, 0, 100, 50};
  SDL_Rect arrowDestRect = {arrowX, arrowY, 200, 100};
  SDL_RenderCopy(renderer, arrow, &arrowSrcRect, &arrowDestRect);
  SDL_Color instructionColor = {255, 255, 255, 255};
  renderText(optionFont, "Select your opponent", SCREEN_WIDTH / 2, SCREEN_HEIGHT - 125, instructionColor);
  renderText(optionFont, "(Use ARROW KEYS to Browse, ENTER to Fight)", SCREEN_WIDTH / 2, SCREEN_HEIGHT - 75, instructionColor);
}

void GameManager::renderPauseMenu() {
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
  SDL_Rect screenRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
  SDL_RenderFillRect(renderer, &screenRect);

  SDL_Texture* pausedRectangle = IMG_LoadTexture(renderer, "../textures/paused.png");
  SDL_Rect pausedSrcRect = {0,0, 320, 180};
  SDL_Rect pausedDestRect = {SCREEN_WIDTH / 2 - 800, 0, 1600, 1000};
  SDL_RenderCopy(renderer, pausedRectangle, &pausedSrcRect, &pausedDestRect);
}

void GameManager::renderGameOverMenu(GameResult gameResult) {
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
  SDL_Rect screenRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
  SDL_RenderFillRect(renderer, &screenRect);

  SDL_Texture* gameOverRectangle = nullptr;
  if (gameResult == VICTORY) {
    gameOverRectangle = IMG_LoadTexture(renderer, "../textures/victory.png");
  } else if (gameResult == DEFEAT) {
    gameOverRectangle = IMG_LoadTexture(renderer, "../textures/defeat.png");
  } else if (gameResult == DRAW) {
    gameOverRectangle = IMG_LoadTexture(renderer, "../textures/draw.png");
  }
  SDL_Rect gameOverSrcRect = {0,0, 320, 180};
  SDL_Rect gameOverDestRect = {SCREEN_WIDTH / 2 - 800, 0, 1600, 1000};
  SDL_RenderCopy(renderer, gameOverRectangle, &gameOverSrcRect, &gameOverDestRect);
}


void GameManager::gameSetup() {
    player1 = new Kanyo(renderer, -100, 1000);

    int enemyType = LEVELS[currentLevelIndex].enemyType;
    if (enemyType == 0) {
      enemy = new Demon(renderer, 800, 1000);
    } else if (enemyType == 1) {      
      enemy = new Executioner(renderer, 800, 1000);
      player1->executioner = true;
    } else if (enemyType == 2) {
      enemy = new Wolf(renderer, 800, 1000);
    }
    
    playerHit = player1->getHitbox();
    enemyHit = enemy->getHitbox();

    playerHurt = player1->getHurtbox();
    enemyHurt = enemy->getHurtbox();
}

void GameManager::gameCleanup() {
    delete player1;
    delete enemy;
}

void GameManager::appCleanup() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_CloseFont(gameFont);
    TTF_Quit();
    SDL_Quit();
}

void GameManager::gameManager() {
    Uint64 currentTime = SDL_GetPerformanceCounter();
    dt = (double)((currentTime - lastTime) * 1000 /
                  (double)SDL_GetPerformanceFrequency()) /
         1000.0;
    lastTime = currentTime;

    if (currentState == GameState::FIGHTING) {

        playerHit = player1->getHitbox();
        enemyHit = enemy->getHitbox();

        playerHurt = player1->getHurtbox();
        enemyHurt = enemy->getHurtbox();

      const Uint8 *state = SDL_GetKeyboardState(NULL);

      player1->handleContinuousInput(state);

      if (player1->getState() != State::DEAD) {
        enemy->decideAction(dt, player1->getDestRectX());
      }
      enemy->update(dt);

      if (enemy->isTransformationStarting()) {
        if (g_isPlayerInputLocked) {
          float directionMultiplier =
              (enemy->getDestRectX() > player1->getDestRectX()) ? -1.0f : 1.0f;

          if (enemy->getCurrentFrame() <= 1) {
            player1->velX = directionMultiplier * KNOCKBACK_FORCE;
          }
        }
      }

      player1->update(dt);

      if (playerHit.w > 0 && SDL_HasIntersection(&playerHit, &enemyHurt)) {
        enemy->takeDmg(player1->getStats().atk);
        player1->incrementMeter();
      }

      if (enemyHit.w > 0 && SDL_HasIntersection(&enemyHit, &playerHurt)) {
        player1->takeDmg(enemy->getStats().atk);
        enemy->incrementMeter();
      }

      bool p1Dead = (player1->getStats().currHp <= 0);
      bool eDead = (enemy->getStats().currHp <= 0);

      if (roundTimer <= 0.0f) {
        roundTimer = 0.0f;
        isTimeUp = true;

        gameResult = DRAW;
        currentState = GameState::GAMEOVER;

      } else {

        Character *loser = nullptr;
        Character *winner = nullptr;

        if (p1Dead) {
          loser = player1;
          winner = enemy;
          gameResult = DEFEAT;
        } else if (eDead) {
          loser = enemy;
          winner = player1;
          gameResult = VICTORY;
        }

        if (loser != nullptr) {
          if (loser->getState() != State::DEAD) {
            loser->setState(State::DEAD);
            winner->setState(State::IDLE);
          }

          int deathFrameCount = loser->getMaxFrames();
          if (loser->getState() == State::DEAD &&
              loser->getCurrentFrame() >= deathFrameCount - 1) {
            currentState = GameState::GAMEOVER;
          }
        }
      }

      if (!isTimeUp) {
        roundTimer -= dt;
      }
    }

}

void GameManager::renderGame() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, background, NULL, &backgroundDestRect);
    if (currentState == GameState::MENU) {
      renderMenu(menuFont);
    } 

    else if (currentState == GameState::FIGHTING ||
             currentState == GameState::PAUSED ||
             currentState == GameState::GAMEOVER) {
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
          currentState = GameState::PAUSED;
        }
      }

      enemy->render(renderer);
      player1->render(renderer);


      player1->renderStatusBars(renderer, P1_HP_BAR_X, HP_BAR_Y, HP_BAR_WIDTH,
                              HP_BAR_HEIGHT, P1_METER_BAR_X, METER_BAR_Y, METER_BAR_WIDTH, METER_BAR_HEIGHT, LEFT);
      enemy->renderStatusBars(renderer, E_HP_BAR_X, HP_BAR_Y, HP_BAR_WIDTH,
                              HP_BAR_HEIGHT, E_METER_BAR_X, METER_BAR_Y, METER_BAR_WIDTH, METER_BAR_HEIGHT, RIGHT);

      
      renderTimer(gameFont, roundTimer);

      if (currentState == GameState::PAUSED) {
        renderPauseMenu();
      }
      if (currentState == GameState::GAMEOVER) {
        renderGameOverMenu(gameResult);
      }
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(10);
}

void GameManager::eventHandler() {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        isRunning = false;
      }
      if (currentState == GameState::MENU) {
        if (event.type == SDL_KEYDOWN) {
          if (event.type == SDL_KEYDOWN) {
          if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_LEFT) {
            currentLevelIndex--;
            if (currentLevelIndex < 0) currentLevelIndex = LEVELS.size() - 1;
          }
          if (event.key.keysym.sym == SDLK_DOWN || event.key.keysym.sym == SDLK_RIGHT) {
            currentLevelIndex++;
            if (currentLevelIndex >= (int)LEVELS.size()) currentLevelIndex = 0;
          }

          if (event.key.keysym.sym == SDLK_RETURN) {
            if (background) SDL_DestroyTexture(background);
            background = IMG_LoadTexture(renderer, LEVELS[currentLevelIndex].texPath.c_str());
            if (!background) std::cerr << "Failed ot load backgoruind" << std::endl;

            gameSetup();
            player1->resetStats();
            enemy->resetStats();
            player1->setDestRectX(-100);
            player1->setDestRectY(SCREEN_HEIGHT - 300);
            enemy->setDestRectX(SCREEN_WIDTH - 600);
            enemy->setDestRectY(SCREEN_HEIGHT - 300);
            roundTimer = MAX_TIME;
            g_isPlayerInputLocked = false;
            isTimeUp = false;
            currentState = GameState::FIGHTING;
          }
          if (event.key.keysym.sym == SDLK_ESCAPE) {
            currentState = GameState::MENU;
          }
        }
          if (event.key.keysym.sym == SDLK_ESCAPE) {
            isRunning = false;
          }
        }
      } else if (currentState == GameState::FIGHTING) {
        player1->handleEventInput(event);
      } else if (currentState == GameState::PAUSED) {
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_q) {
          currentState = GameState::MENU;
        }
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_RETURN) {
          currentState = GameState::FIGHTING;
        }
      } else if (currentState == GameState::GAMEOVER) {
        if (event.type == SDL_KEYDOWN) {
          if (event.key.keysym.sym == SDLK_RETURN) {
            currentState = GameState::MENU;
            gameCleanup();
          }
          if (event.key.keysym.sym == SDLK_q) {
            isRunning = false;
          }
        }
      }
    }
}

GameManager::GameManager() {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    std::cerr << "SDL not init. SDL_Error: " << SDL_GetError() << std::endl;
    return;
  }

  if (TTF_Init() == -1) {
    std::cerr << "SDL_ttf could not initialize! TTF Error: " << TTF_GetError()
              << std::endl;
  }

  if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
    std::cerr << "sdl image didnt init. imgerror: " << IMG_GetError()
              << std::endl;
    SDL_Quit();
    return;
  }

  window = SDL_CreateWindow("Tale of the samurai", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT,
                            SDL_WINDOW_SHOWN);

  if (window == nullptr) {
    std::cerr << "window creation failed SDL_Error: " << SDL_GetError()
              << std::endl;
    return;
  }

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (renderer == nullptr) {
    std::cerr << "renderer creation failed SDL_Error: " << SDL_GetError()
              << std::endl;
    return;
  }
  gameFont = TTF_OpenFont("../fonts/Roboto-Bold.ttf", 96);
  menuFont = TTF_OpenFont("../fonts/Roboto-Regular.ttf", 24);
  background = IMG_LoadTexture(renderer, "../textures/background.png");
  backgroundDestRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

  currentState = GameState::MENU;

  player1 = nullptr;
  enemy = nullptr;
}