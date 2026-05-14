#include <iostream>
#include "MacUILib.h"

// add the headers we modified
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"
#include "objPosArrayList.h"

using namespace std;

#define DELAY_CONST 100000

// add necessays globals
#define boardWidth 30
#define boardHeight 15
#define borderSymbol '#'


GameMechs* mainGameMechs;
bool exitFlag;
Player* player;


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    Initialize();

    while(exitFlag == false)  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    mainGameMechs = new GameMechs(boardWidth, boardHeight);


    // let gameMechs control the exit condition
    exitFlag = mainGameMechs->getExitFlagStatus();

    //on heap
    player = new Player(mainGameMechs);

    //temporary object position for the player
    objPos headPos;
    player->getHeadPos(headPos);

    //spawn food anywhere but head
    mainGameMechs->generateFoodPos(headPos);
}

void GetInput(void)
{
    if (MacUILib_hasChar())
    {
        char charInput = MacUILib_getChar();

        mainGameMechs->setInput(charInput);


        if (charInput == ' ')
        {
            mainGameMechs->setExitTrue();
            
        }
    }
   
}

void RunLogic(void)
{
    // move player
    player->updatePlayerDir();
    player->movePlayer();

    // get head position after moving
    objPos headPos;
    player->getHeadPos(headPos);

    objPos foodPos = mainGameMechs->getFoodPos();

    // food check
    if(headPos.isPosEqual(&foodPos))
    {
        // if food eaten, grow
        mainGameMechs->incrementScore();
        mainGameMechs->generateFoodPos(headPos);
    }

    else
    {
        // if no food eaten, keep length
        player->removeTail();
    }

    objPosArrayList* bodyList = player->getPlayerPos();

    // iterate through list, but skip the head
    for (int i=1; i< bodyList->getSize(); i++)
    {
        //gets body segments
        objPos segment = bodyList ->getElement(i);
        
        // if head collides with body
        if (segment.isPosEqual(&headPos))
        {
            mainGameMechs->setLoseFlag();
            mainGameMechs->setExitTrue();

            break;
        }
    }
    
    exitFlag = mainGameMechs->getExitFlagStatus();
}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    objPosArrayList* bodyList = player->getPlayerPos();
    
    // look row by row
    for(int row = 0; row < mainGameMechs->getBoardSizeY(); row++)
    {
        // look index by index in each row
        for (int col = 0; col < mainGameMechs->getBoardSizeX(); col++)
        {
            // draw border (perimeter)
            if (row == 0 || row == mainGameMechs->getBoardSizeY() - 1 || col == 0 || col == mainGameMechs->getBoardSizeX() - 1)
            {
                MacUILib_printf("%c", borderSymbol);
            }

            
            else
            {
                char symbol = 0;

                // make a temporary objPos to use the current position
                objPos temporary(col, row, '0');

                //check body portion
                bool isBody = false;
                for(int i = 0; i < bodyList->getSize(); i++)
                {
                    objPos segment = bodyList->getElement(i);

                    if(segment.isPosEqual(&temporary))
                    {
                        symbol = segment.getSymbol();
                        isBody = true;
                        break;
                    }
                }

                //check for food if the object is not apart of body
                if(!isBody)
                {
                    objPos foodPos = mainGameMechs->getFoodPos();
                    if (foodPos.isPosEqual(&temporary))
                    {
                        symbol = foodPos.getSymbol();
                    }
                }

                // if theres something to be drawn, draw it
                if (symbol != 0)
                {
                    MacUILib_printf("%c", symbol);
                }

                // if not, make it a blank space
                else
                {
                    MacUILib_printf(" ");
                }
            }
        }

        MacUILib_printf("\n");
        
    }

    //display score

    MacUILib_printf("Score: %d", mainGameMechs->getScore());

}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    MacUILib_clearScreen();    

    // show lose message when player loses
    if (mainGameMechs->getLoseFlagStatus())
    {
        MacUILib_printf("Game over! You lost :(\n");
        MacUILib_printf("Thanks for playing! :)\n");
    }

  
    
    

    delete mainGameMechs;

    delete player;

    MacUILib_uninit();
}
