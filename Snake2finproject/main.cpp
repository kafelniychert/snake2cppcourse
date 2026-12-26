/**
 * @file main.cpp
 * @brief Entry point for the Snake 2 application.
 */

#include "gamemanager.h"

/**
 * @brief Run the game with one manager whose lifetime covers every round.
 *
 * @details Construct the manager on the stack and call GameManager::run(). When the loop returns,
 *          leaving this scope destroys the manager and any remaining board objects.
 *
 * @return Zero after the game window closes normally.
 */
int main(void)
{
    GameManager manager;
    manager.run();
    return 0;
}
