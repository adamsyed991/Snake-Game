#include "GameMechs.h"


GameMechs::GameMechs()
{
    exitFlag = false;
    loseFlag = false;
    score = 0;
    input =0;

    // default board size
    boardSizeX = 30;
    boardSizeY = 15;


    // seeding RNG to use rand() later in food generation at random spots
    srand(time(NULL));
}
GameMechs::GameMechs(int boardX, int boardY)
{
    exitFlag = false;
    loseFlag = false;
    score = 0;
    input =0;
    
    // let user pick size
    boardSizeX = boardX;
    boardSizeY = boardY;

    // seeding RNG to use rand() later in food generation at random spots
    srand(time(NULL));
}

// do you need a destructor?

// no, because no heap memory used
// declared now for potential needs

GameMechs::~GameMechs()
{
    
}

bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
    
}
    

char GameMechs::getInput() const
{
    return input;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore()
{
    score++;
}

int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}



void GameMechs::setExitTrue()
{
    exitFlag = true;
}

void GameMechs::setLoseFlag()
{
    loseFlag = true;
    
}

void GameMechs::setInput(char this_input)
{
    input = this_input;
}

void GameMechs::clearInput()
{
    input = 0;
}


// More methods should be added here

//check if correct and draw food

void GameMechs::generateFoodPos(objPos blockOff)
{

    
    //preliminary random values
   
        food.pos->x = (rand() % (boardSizeX-2))+1;
        food.pos->y = (rand() % (boardSizeY-2))+1;

        // keep it in bounds
        if(food.pos->y == 0)
        {
            food.pos->y = 1;

        } else if(food.pos->x == 0)
        {
            food.pos->x = 1;
        }
        
        //regenerates food if it spawns on top of player
        while (food.isPosEqual(&blockOff))
        {
            food.pos->x = (rand() % (boardSizeX-2))+1;
            food.pos->y = (rand() % (boardSizeY-2))+1;

            if(food.pos->y == 0)
            {
             food.pos->y = 1;
            } else if(food.pos->x == 0)
            {
                food.pos->x = 1;
            }
        }

        //food symbol

        food.symbol = 'F';

}

objPos GameMechs::getFoodPos() const
{
    return food;
} 
