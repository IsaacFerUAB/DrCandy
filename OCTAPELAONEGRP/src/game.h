/**
 * Game logic and rendering implementation. 
 */
#ifndef GAME_H
#define GAME_H

#include "graphics.h"
#include "controller.h"
#include "board.h"
/**
 * Main game class: keep track of the game state it. 
 * When run_graphic_game() is called, the game loop will call
 * update() and render() every frame, in that order.
 */
const int START_X = 5;
const int START_Y = -1;

class Game
{
public:
    Game();

    ~Game();

    /// Run the game loop
    void run();

    /**
     * Update the game state. Called every frame when run().
     * This part is not expected to do any rendering.
     * 
     * @param controller the Controller to use for input handling.
     */
    void update(const Controller& controller);

    /**
     * Draw the next frame. Called once per frame, after update().
     * 
     * @param graphics the GraphicManager to use for rendering.
     */
    void render(GraphicManager& graphics);

    /**
     * Serialize and write the current game state (board and falling block) to a file.
     * @param output_path path where to save the game state.
     * @return true if the dump was successful, false otherwise.
     */
    bool dump(const std::string& output_path) const;

    /**
     * Load a serialized game state (board and falling block) from a file created with dump().
     * @param input_path path from which to load the game state.
     * @return true if the load was successful, false otherwise.
     */
    bool load(const std::string& input_path);

    /// @return true if this game is equal to the other game (same board state and falling block)
    bool operator==(const Game& other) const;

    void setBlockCord(const int x, const int y) { m_blockX = x; m_blockY = y;}
private:

    int m_frame; //contador de frames (60)
    Board m_board; //el board

    //El bloque de caramelos que cae i su cordenada (CANDY INFERIOR)
    int m_blockX;
    int m_blockY;
    Candy* m_bloqueCandy[3];
};
#endif

//Crear el board,
//actualizar el board when(isKeyPressed (CONTROLLER)
//Generar el falling block compuesto de 3 candys aleatorios
//EL DUMP Y LOAD GAME