#include "utilities/headers/GameManager.h"
bool  g_isPlayerInputLocked = false;

int main() {
    GameManager gameManager;

    while (gameManager.isRunning) {
        gameManager.eventHandler();
        gameManager.gameManager();
        gameManager.renderGame();
    }

    gameManager.appCleanup();
    return 0;
}
