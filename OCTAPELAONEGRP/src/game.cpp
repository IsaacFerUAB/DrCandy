#include "game.h"
#include <random>
#include "graphics.h"
#include "candy.h"
#include <cstdlib>
#include <ctime>

Game::Game()
{
    
    // Implement your code here
    m_frame = 0;
    m_blockX = START_X;
    m_blockY = START_Y; //fuera del tablero
    
    for(int i = 0; i < 3; i++)
    {
        m_bloqueCandy[i] = new Candy(generateRandomCandy());
    }

}

Game::~Game()
{
    for (int i = 0; i < 3; ++i)
    {
        delete m_bloqueCandy[i];
        m_bloqueCandy[i] = nullptr;
    }
}

void Game::update(const Controller& controller)
{
    // Implement your code here
    if (controller.isRightPressed() && (m_blockX < m_board.getWidth()) && (m_board.getCell(m_blockX + 1, m_blockY) == nullptr))
        m_blockX++;
    else if (controller.isLeftPressed() && (m_blockX > 0) && ((m_board.getCell(m_blockX - 1, m_blockY) == nullptr)))
        m_blockX--;
    else if (controller.isDownPressed() && (m_blockY < m_board.getHeight()) && (m_board.getCell(m_blockX, m_blockY-1) == nullptr))
        m_blockY++;

    m_frame++;
    if (m_frame >= 60)
    {
        m_frame = 0;
        if ((m_blockY < m_board.getHeight()) && (m_board.getCell(m_blockX, m_blockY - 1) == nullptr))
            m_blockY++;
    }
}

void Game::render(GraphicManager& graphics)
{
    // Implement your code here
    
    // Note: the following code exhibits the main graphic library features
    // Board: border [draw rectangles] and a single piece of candy
    const int board_size = 10;
    const int board_padding = 3;
    graphics.drawRectangle(
        CANDY_IMAGE_HEIGHT * board_padding, CANDY_IMAGE_HEIGHT * board_padding,
        CANDY_IMAGE_WIDTH * board_size,
        CANDY_IMAGE_HEIGHT * board_size,
        5, 150, 150, 150);
    // Board: place a candy piece
    graphics.drawImage(Candy(CandyType::TYPE_PURPLE).getResourceName(),
        CANDY_IMAGE_WIDTH * 3,
        CANDY_IMAGE_HEIGHT * 3);
    // Title [draw images]
    graphics.drawImage("img/logo_small.png", 10, 10);
    // Score and footer [draw text]
    graphics.drawText("Movement: [Up] [Down] [Left] [Right]  --  "
                      "Buttons: [Q] [W] [E]  --  Exit [ESC]",
                      25, 700, 20, 100, 100, 100);
    graphics.drawText("Score: ", 450, 10, 70, 125, 200, 125);
}

void Game::run()
{
    const int screen_width = 750;
    const int screen_height = 750;
    const int bg_red = 255;
    const int bg_green = 255;
    const int bg_blue = 255;
    runGraphicGame(*this, screen_width, screen_height, bg_red, bg_green, bg_blue);
}

bool Game::dump(const std::string& output_path) const
{
    if(Board::dump(output_path)){
        ofstream archivo;
        archivo << 
    }

    
    

    
    
    


    archivo.close();
    
    return true;
}

bool Game::load(const std::string& input_path)
{
    // Implement your code here
    return false;
}

bool Game::operator==(const Game& other) const
{
    // Implement your code here
    return false;
}


//FUNCIONES AUXILIARES
CandyType Game::generateRandomCandy()
{
    CandyType cType;
    
    int randomNumber = std::rand() % 6 + 1;
    switch(randomNumber) 
    {
        case(1):
            cType = CandyType::TYPE_RED;
            break;
        case(2):
            cType = CandyType::TYPE_BLUE;
            break;
        case(3):
            cType = CandyType::TYPE_YELLOW;
            break;
        case(4):
            cType = CandyType::TYPE_GREEN;
            break;
        case(5):
            cType = CandyType::TYPE_PURPLE;
            break;
        case(6):
            cType = CandyType::TYPE_ORANGE;
            break;
    }

    return cType;
}
