#include "bullet.hpp"
#include <mutex>
#include <condition_variable>
#include <chrono>

Bullet::Bullet(GameState *game, Buttons *buttons) : game(game), buttons(buttons) {};

void Bullet::bulletInputThread()
{
    std::unique_lock<std::mutex> lock(game->gameMutex);
    auto shootBullet = [&]
    { game->bullets.push_back({game->shipPos.x + 7, game->shipPos.y + (shipHeight / 2)}); };

    while (game->running)
    {
        game->shootButton_cv.wait(lock);
        shootBullet();

        /* TODO: Shoot bullet thread
         * If shoot button has been tapped (changed state),
         * add ONE new bullet
         *

         *
         * 1) Delay / lock / wait?
         * 2) If tapped, add ONE new bullet to game->bullets at ships x,y *    position
         * 3) Is sync required?
         *
         * If button is held down, only one shot must be fired!
        */
    }
}

void Bullet::bulletUpdateThread()
{
    while (game->running)
    {
        // Running at fixed speed (bullet movement)
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
        {
            /* TODO: Update bullets (move right)
             * 1) Is locking required?
             * 2) For each game->bulles, move them 1 px horisontally
             * 3) Is sync required?
             */
            std::lock_guard<std::mutex> lock(game->gameMutex);
            if(!game->pause){
                for (int i = 0; i < game->bullets.size(); i++) {
                    game->bullets[i].x++;
                }
                game->cv.notify_one();
            }

            // Delete bullet when out of screen
            for (auto b = game->bullets.begin(); b != game->bullets.end();)
            {
                if (b->x > displayWidth)
                {
                    b = game->bullets.erase(b); // get next valid iterator (original b invalidated by erase)
                }
                else
                {
                    ++b; // normal increment if no erase
                }
            }
        }
    }
}
