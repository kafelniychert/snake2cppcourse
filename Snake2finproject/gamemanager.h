/**
 * @file gamemanager.h
 * @brief Round management, input, collisions, rendering and score persistence.
 */

#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "raylib.h"
#include "constants.h"
#include "entity.h"
#include "snake.h"
#include <memory>
#include <optional>
#include <vector>

/**
 * @brief Own the round state, shared textures and objects placed on the board.
 *
 * @details GameManager runs the menu, playing, game-over and victory states. It owns the snake through
 *          std::unique_ptr and deletes the board objects stored as Entity pointers. The occupancy array
 *          tracks stationary items separately from the snake's moving path.
 *
 * @see run()
 */
class GameManager {
private:
    // Each texture is loaded once and shared across rounds.
    Texture2D headTexture; ///< Head sprite shared across rounds.
    Texture2D bodyTextureStraight; ///< Sprite for two opposite edges.
    Texture2D bodyTextureCurved; ///< Sprite for two neighboring edges.
    Texture2D bodyTextureTail; ///< Tapered sprite for the last segment.
    Texture2D foodTexture; ///< Sprite shared by all apples.
    Texture2D bananaTexture; ///< Sprite shared by all bonus bananas.
    Texture2D cactusTexture; ///< Sprite shared by all obstacles.
    Texture2D texStart; ///< Full-screen menu artwork.
    Texture2D texWin; ///< Victory artwork behind the win counter.

    // These totals survive restarts and are stored in save.txt.
    int highScore = 0; ///< Highest score recorded across completed rounds.
    int wins = 0; ///< Recorded victories, excluding any pending win.

    // The manager owns these pointers. The snake is tracked separately.
    std::vector<Entity*> allGameObjects; ///< Owned fruit and cacti, drawn through Entity pointers.
    bool occupied[Constants::GRID_COLS][Constants::GRID_ROWS] = {}; ///< [column][row] for fruit and cacti.
    std::unique_ptr<Snake> snake; ///< Sole owner of the active snake, empty before the first start.
    int score; ///< Points in the current round, displayed as Aura.
    int flag;  ///< 0 = menu, 1 = playing, 2 = game over, 3 = victory.

    /**
     * @brief Release the shared textures while the graphics context is still open.
     *
     * @details Unload the seven tile textures and the two backgrounds after the main loop finishes.
     *
     * @pre init() has loaded the textures and the window remains open.
     */
    void end();

    /**
     * @brief Load the seven tile textures and both full-screen backgrounds.
     *
     * @details Prepare the snake, both fruits and the cactus at grid scale. Load the menu and victory
     *          images at their original dimensions for full-screen drawing.
     *
     * @pre The graphics window is open and the resources directory is accessible.
     */
    void init();

    /**
     * @brief Replace the previous snake with a new one at the starting cell.
     *
     * @details Create a right-facing snake just left of the center column. Assigning the new unique
     *          pointer destroys the previous snake and its body nodes.
     */
    void startSnake();

    /**
     * @brief Delete every remaining board item and free its cell for the next round.
     *
     * @details Destroy the objects through their virtual destructors, clear the pointer vector and mark
     *          every cell free in the occupancy array.
     *
     * @post The item collection is empty. The snake is managed separately.
     */
    void resetObjects();

    /**
     * @brief Place one fruit or cactus on a randomly selected free cell.
     *
     * @details Exclude existing objects, the snake and the cell directly ahead of its head.
     *          For food, roll once to choose an apple or a bonus banana. Reserve the chosen cell
     *          before the next spawn attempt.
     *
     * @param[in] isFood True for fruit, false for a lethal cactus.
     * @return True if the object was placed, false if no valid cell remained.
     * @pre A snake has been created for the current round.
     */
    bool spawnObject(bool isFood);

    /**
     * @brief Resolve a collision between the head and the item in its cell, if any.
     *
     * @details Compare the head position with each board item and use dynamic_cast to identify a match.
     *          A lethal cactus stops the snake and stays on screen. Each fruit adds its point value, grows
     *          the snake by one segment and is removed from the board and the object list.
     *
     * @pre The snake has completed its movement step.
     */
    void eat();

    /**
     * @brief Start a fresh round when Enter is held on the menu.
     *
     * @details Set the playing state, create a new snake and clear the board items. Leave the menu
     *          unchanged if Enter is up.
     */
    void checkForGameStart();

    /**
     * @brief On Space, record the result and return to the menu.
     *
     * @details A win increments the win count. Both end states update the high score if needed and save
     *          the totals. Reset the round score, snake and board only after recording the result.
     */
    void checkForGameRestart();

    /**
     * @brief Write the high score followed by the number of wins, one integer per line.
     *
     * @details Open save.txt in the working directory for replacement. If opening it fails, report the
     *          error on the standard error stream and return without changing the in-memory totals.
     */
    void saveData();

    /**
     * @brief Read both totals or initialize them to zero if the save is missing or invalid.
     *
     * @details Read the high score first and the win count second. If either extraction fails, discard
     *          both values to avoid retaining an incomplete record.
     */
    void loadData();

    /**
     * @brief Read the current directional input.
     *
     * @details Check arrows and WASD in left, right, up, down order. If no direction is active, the Z +
     *          O + V shortcut sets the score to 66. The caller keeps the queued heading when no
     *          direction is returned.
     *
     * @return The first active direction, or std::nullopt if no direction key is held.
     */
    std::optional<Constants::Direction> handleInput();

    /**
     * @brief Render one frame for the current game state.
     *
     * @details Clear the window, draw the screen selected by flag and present it once.
     * @pre The window is open and the textures are loaded.
     * @author ChatGPT (original implementation)
     */
    void drawFrame() const;

    /**
     * @brief Draw the main menu.
     *
     * @details Scale the start image to the window and show the Enter prompt.
     */
    void drawMenu() const;

    /**
     * @brief Draw the board shared by the playing and game-over screens.
     *
     * @details Draw the tiles first, then the fruit and cacti, and finally the snake.
     * @pre A snake has been created for the current round.
     */
    void drawBoard() const;

    /**
     * @brief Draw the active round.
     *
     * @details Overlay the current score on the board in the upper-right corner.
     */
    void drawGame() const;

    /**
     * @brief Draw the final board after a loss.
     *
     * @details Show the restart prompt, final score and either the previous record or a new record message.
     */
    void drawGameOver() const;

    /**
     * @brief Draw the victory screen.
     *
     * @details Show the victory artwork, restart prompt and total including the pending win.
     *          Restarting or closing the game records that win.
     */
    void drawVictory() const;

public:
    /**
     * @brief Start in the menu with zero points.
     *
     * @details Initialize the score and state before the window opens. run() later reads the saved
     *          totals and loads the textures.
     */
    GameManager();

    /**
     * @brief Delete any board items left when the application exits.
     *
     * @details Delete each remaining object through its Entity pointer and clear the vector. The unique
     *          pointer releases the snake automatically.
     */
    ~GameManager();

    /**
     * @brief Manage the window and run the menu, gameplay and end screens until the user exits.
     *
     * @details Load saved totals and textures once. Each frame handles input, advances separate timers
     *          for movement, fruit and cacti during play, and draws the active screen. The score shortens the move
     *          interval down to the configured minimum. On exit, release textures before closing the
     *          window and record any pending end-screen result.
     *
     * @see drawFrame()
     * @see checkForGameRestart()
     * @see saveData()
     */
    void run();
};

#endif
