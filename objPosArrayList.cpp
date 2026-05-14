#include "objPosArrayList.h"

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

objPosArrayList::objPosArrayList()
{
    arrayCapacity = 200;
    listSize = 0;

    aList = new objPos[arrayCapacity];

}


objPosArrayList::~objPosArrayList()
{
    delete[] aList;
    aList = nullptr;
}

int objPosArrayList::getSize() const
{
    return listSize;
}


void objPosArrayList::insertHead(objPos thisPos)
{
    
    if(listSize == arrayCapacity)
    {return;}

    //for every element in list, shift index up by one, insert thisPos at index 0
    //start at last element
    int i;
    for(i = listSize; i > 0; i--)
    {
        //current array index = last index
        aList[i] = aList[i - 1];
    }

    aList[0] = thisPos;
    
    listSize = listSize + 1;
}


void objPosArrayList::insertTail(objPos thisPos)
{
    //dont continue
    if(listSize == arrayCapacity)
    {return;}

    //insert position to last value of list
    aList[listSize] = thisPos;
    listSize++;
}

void objPosArrayList::removeHead()
{
    if(listSize == 0)
    {return;}

    for(int i = 0; i < listSize - 1; i++)
    {
        aList[i] = aList[i+1];
    }
    listSize--;
}

void objPosArrayList::removeTail()
{
    if(listSize == 0)
    {return;}
    listSize--;
}

objPos objPosArrayList::getHeadElement() const
{
    return aList[0];
}

objPos objPosArrayList::getTailElement() const
{
    return aList[listSize - 1];
}

objPos objPosArrayList::getElement(int index) const
{
    return aList[index];
}

