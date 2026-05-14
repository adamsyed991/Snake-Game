#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    // more actions to be included

    //create the body list
    playerPosList = new objPosArrayList;

    int rows = mainGameMechsRef->getBoardSizeY();
    int cols = mainGameMechsRef->getBoardSizeX();


    // set player to middle
    int initialX = cols / 2;
    int initialY = rows / 2;

    // force player on the board
    if (initialX <= 0)
    {
        initialX = 1;
    }

    if (initialY <= 0)
    {
        initialY = 1;
    }

    if (initialX >= cols - 1)
    {
        initialX = cols - 2;
    }

    if (initialY >= rows - 1)
    {
        initialY = rows - 2;
    }


    // start the list off with the head
    objPos head(initialX, initialY, '*');

    playerPosList->insertHead(head);

}


Player::~Player()
{
    // delete any heap members here
    delete playerPosList;

}

objPosArrayList* Player::getPlayerPos() const
{
    // return the entire body list
    return playerPosList;
}

void Player::updatePlayerDir()
{
        // PPA3 input processing logic
        
    char inputChar = mainGameMechsRef->getInput();
    
    if (inputChar !=0)
    {
        switch(inputChar)
        {
            case 'w':
            case 'W':
                if (myDir == STOP || myDir == LEFT || myDir == RIGHT)
                {
                    myDir = UP;
                }
                break;

            case 's':
            case 'S':
                if (myDir == STOP || myDir == LEFT || myDir == RIGHT)
                {
                    myDir = DOWN;
                }
                break;

            case 'a':
            case 'A':
                if (myDir == STOP || myDir == UP || myDir == DOWN)
                {
                    myDir = LEFT;
                }
                break;

            case 'd':
            case 'D':
                if (myDir == STOP || myDir == UP || myDir == DOWN)
                {
                    myDir = RIGHT;
                }
                break;

            default:
                break;
        }

        mainGameMechsRef->clearInput();
    }
}

void Player::movePlayer()
{
    // PPA3 Finite State Machine logic

    int rows = mainGameMechsRef->getBoardSizeY();
    int cols = mainGameMechsRef->getBoardSizeX();

    // get head position
    objPos currentHead = playerPosList->getHeadElement();
    int newX = currentHead.pos->x;
    int newY = currentHead.pos->y;

    //player movement
    if (myDir == UP)
    {
        newY-= 1;
    }

    else if (myDir == DOWN)
    {
        newY+= 1;
    }

    else if (myDir == LEFT)
    {
        newX-= 1;
    }

    else if (myDir == RIGHT)
    {
        newX+= 1;
    }


    // wraparound
    if (newX <= 0)
    {
        newX = cols - 2;
    }

    else if (newX >= cols - 1)
    {
        newX = 1;
    }


    if (newY <= 0)
    {
        newY = rows - 2;
    }

    else if (newY >= rows - 1)
    {
        newY = 1;
    }

    objPos newHead(newX,newY, '*');


    // put head at front
    playerPosList->insertHead(newHead);

    
}

// More methods to be added

void Player::getHeadPos(objPos &returnPos) const
{

    // copy head into returnPos
    if (playerPosList ->getSize() > 0)
    {
        objPos head = playerPosList->getHeadElement();
        returnPos.setObjPos(head);
    }
    
}

void Player::removeTail()
{
    if (playerPosList->getSize() > 0)
    {
        playerPosList->removeTail();
    }
}

