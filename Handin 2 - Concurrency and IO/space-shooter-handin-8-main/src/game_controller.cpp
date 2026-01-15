#include "game_controller.hpp"
#include <mutex>
#include <chrono>
#include <iostream>

GameController::GameController(GameState *game): game(game) {};

void GameController::gameControllerThread() {
    while (game->running) {
        // Wait a fixed time
        //std::this_thread::sleep_for(std::chrono::milliseconds(125)); // dropped this becouse we dont need the check per 125ms

        std::unique_lock<std::mutex> lock(game->gameMutex);
        // Wait for enemy or bullet for max 125 ms
        // game->cv.wait_for(lock, std::chrono::milliseconds(125));

        // Wait for enemy or bullet
        game->cv.wait(lock);

        // Collision detection
        for (auto b = game->bullets.begin(); b != game->bullets.end();) {
            bool hit = false;
            for (auto e = game->enemies.begin(); e != game->enemies.end();) {
                if (abs(b->x - e->x) <= 1  && (abs(b->y - e->y)<enemyHeight)) { // gør skudet bredere
                    e = game->enemies.erase(e);
                    game->score++;
                    hit = true;
                }
                else
                {
                    ++e;
                }
            }
            if (hit) 
            {
                b = game->bullets.erase(b);
            } 
            else 
            {
                ++b;
            }
        }
        //shipcolission 
        

        // Game over condition
        // for (auto &e : game->enemies) {
        //     if (e.x <= 0) {
        //         game->running = false;
        //     }
        // }
    }
}
