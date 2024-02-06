// Fill out your copyright notice in the Description page of Project Settings.


#include "RoomGenerator.h"

// Sets default values
ARoomGenerator::ARoomGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ARoomGenerator::randomRoom(vector<roomType> rooms)
{
    int roomNum = 0;
    int startYMod = 0;
    int startXMod = 0;
    int roomPlaced = 1;
    int roomDirection = 0;
    int failed = 0;


    roomDirection = rand();

    do
    {
        roomDirection = roomDirection % 4;

        if (grid[doorY[0]][doorX[0]].placeHolder == 1 || grid[doorY[0]][doorX[0]].placeHolder == -1)
        {
            if (doorX.size() != 1)
            {
                doorX.erase(doorX.begin());
                doorY.erase(doorY.begin());
            }
            else
                roomPlaced = 0;
        }
        else
        {
            if (grid[doorY[0]][doorX[0]].placeHolder % 2 == 0 && roomDirection == 0)
            {
                int counter = 0;
                do
                {
                    roomNum = rand() % rooms.size();
                    startXMod = rand() % rooms[roomNum].sizeX;
                    roomPlaced = addToGrid(rooms[roomNum], doorX[0] - startXMod, doorY[0] + 1 - rooms[roomNum].sizeY, 2);
                    if (roomPlaced == 1)
                        counter++;
                    if (counter > 15)
                    {
                        for (int i = 4; i > 0; i--)
                        {
                            roomPlaced = addToGrid(oneByOne, doorX[0], doorY[0], i);
                            if (roomPlaced == 0)
                            {
                                i = -1;
                            }
                            else if (i == 1 && roomPlaced == 1)
                            {
                                failed = 1;
                                roomPlaced = 0;
                            }

                        }
                    }
                } while (roomPlaced == 1);
                if (failed == 0)
                {
                    doorX.erase(doorX.begin());
                    doorY.erase(doorY.begin());
                }
                else
                    roomPlaced = 1;
            }

            if (grid[doorY[0]][doorX[0]].placeHolder % 3 == 0 && roomDirection == 1)
            {
                int counter = 0;
                do
                {
                    roomNum = rand() % rooms.size();
                    startYMod = rand() % rooms[roomNum].sizeY;
                    roomPlaced = addToGrid(rooms[roomNum], doorX[0] - rooms[roomNum].sizeX + 1, doorY[0] - rooms[roomNum].sizeY + 1 + startYMod, 2);
                    if (roomPlaced == 1)
                        counter++;
                    if (counter > 15)
                    {
                        for (int i = 4; i > 0; i--)
                        {
                            roomPlaced = addToGrid(oneByOne, doorX[0], doorY[0], i);
                            if (roomPlaced == 0)
                            {
                                i = -1;
                            }
                            else if (i == 1 && roomPlaced == 1)
                            {
                                failed = 1;
                                roomPlaced = 0;
                            }

                        }
                    }
                } while (roomPlaced == 1);
                if (failed == 0)
                {
                    doorX.erase(doorX.begin());
                    doorY.erase(doorY.begin());
                }
                else
                    roomPlaced = 1;
            }

            if (grid[doorY[0]][doorX[0]].placeHolder % 5 == 0 && roomDirection == 2)
            {
                int counter = 0;

                do
                {
                    roomNum = rand() % rooms.size();
                    startXMod = rand() % rooms[roomNum].sizeX;
                    roomPlaced = addToGrid(rooms[roomNum], doorX[0] - rooms[roomNum].sizeX + 1 + startXMod, doorY[0], 2);
                    if (roomPlaced == 1)
                        counter++;
                    if (counter > 15)
                    {
                        for (int i = 4; i > 0; i--)
                        {
                            roomPlaced = addToGrid(oneByOne, doorX[0], doorY[0], i);
                            if (roomPlaced == 0)
                            {
                                i = -1;
                            }
                            else if (i == 1 && roomPlaced == 1)
                            {
                                failed = 1;
                                roomPlaced = 0;
                            }

                        }
                    }
                } while (roomPlaced == 1);
                if (failed == 0)
                {
                    doorX.erase(doorX.begin());
                    doorY.erase(doorY.begin());
                }
                else
                    roomPlaced = 1;
            }

            if (grid[doorY[0]][doorX[0]].placeHolder % 7 == 0 && roomDirection == 3)
            {
                int counter = 0;
                do
                {
                    roomNum = rand() % rooms.size();
                    startYMod = rand() % rooms[roomNum].sizeY;
                    roomPlaced = addToGrid(rooms[roomNum], doorX[0], doorY[0] - startYMod, 2);
                    if (roomPlaced == 1)
                        counter++;
                    if (counter > 15)
                    {
                        for (int i = 4; i > 0; i--)
                        {
                            roomPlaced = addToGrid(oneByOne, doorX[0], doorY[0], i);
                            if (roomPlaced == 0)
                            {
                                i = -1;
                            }
                            else if (i == 1 && roomPlaced == 1)
                            {
                                failed = 1;
                                roomPlaced = 0;
                            }

                        }
                    }
                } while (roomPlaced == 1);
                if (failed == 0)
                {
                    doorX.erase(doorX.begin());
                    doorY.erase(doorY.begin());
                }
                else
                    roomPlaced = 1;
            }
        }

        failed = 0;
        roomDirection++;
    } while (roomPlaced == 1);
}

int ARoomGenerator::addToGrid(roomType room, int startX, int startY, int minDoors)
{
    int doorPossibilities = 0;
    int doors = 0;
    bool isOverlap = 0;
    bool isFailed = 0;
    if (grid[startY][startX].placeHolder == 1 || grid[startY][startX].placeHolder == -1)
    {
        if (grid[doorY[0]][doorX[0]].placeHolder == 1 || grid[doorY[0]][doorX[0]].placeHolder == -1)
        {
            isOverlap = 1;
            isFailed = 1;
        }
    }
    if (startX + (room.sizeX - 1) < 29 && startX > 1 && startY + (room.sizeY - 1) < 29 && startY > 1)
    {
        if (isOverlap == 0)
        {
            for (int y = startY; y < (startY + room.sizeY); y++)
            {
                for (int x = startX; x < (startX + room.sizeX); x++)
                {
                    // checks if box is filled
                    if (grid[y][x].placeHolder == 1 || grid[y][x].placeHolder == -1)
                        isOverlap = 1;

                    // checks how many sides are open
                    if (x == startX + (room.sizeX - 1) && doors < room.numDoors && x < 28)
                    {
                        if (grid[y][x + 1].placeHolder != 1)
                            doorPossibilities++;
                    }
                    if (x == startX && doors < room.numDoors && x > 2)
                    {
                        if (grid[y][x - 1].placeHolder != 1)
                            doorPossibilities++;
                    }
                    if (y == startY + (room.sizeY - 1) && doors < room.numDoors && y < 28)
                    {
                        if (grid[y + 1][x].placeHolder != 1)
                            doorPossibilities++;
                    }
                    if (y == startY && doors < room.numDoors && y > 2)
                    {
                        if (grid[y - 1][x].placeHolder != 1)
                            doorPossibilities++;
                    }
                }
            }
        }
    }
    else
        isOverlap = 1;

    while (doors < minDoors && isOverlap == 0)
    {
        for (int y = startY; y < (startY + room.sizeY); y++)
        {
            for (int x = startX; x < (startX + room.sizeX); x++)
            {
                // checks if it is blank or completely filled
                if (grid[y][x].placeHolder == 0)
                {
                    grid[y][x].placeHolder = room.wallType.back().placeHolder;
                }
                // checks if a door is already nearby
                else
                {
                    if (grid[y][x].placeHolder % 2 == 0)
                    {
                        //spawn door north
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 3 == 0)
                    {
                        //spawn door east
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 5 == 0)
                    {
                        // spawn door south
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 7 == 0)
                    {
                        //spawwn door west
                        doors++;
                    }

                    grid[y][x].placeHolder = 1;

                }



                int doorRatio = 0;
                if (doorPossibilities < room.numDoors)
                    doorRatio = 1;
                else
                    doorRatio = doorPossibilities / room.numDoors;


                // chooses whether to spawn door
                if (x == startX + (room.sizeX - 1) && doors < room.numDoors && x < 28)
                {
                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y][x + 1].placeHolder == 0)
                        {
                            grid[y][x + 1].placeHolder = 7;
                            doors++;
                            //doorX.push_back(x + 1);
                            doorX.insert(doorX.end() - 1, x + 1);
                            doorY.insert(doorY.end() - 1, y);
                        }
                        else if (grid[y][x + 1].placeHolder > 1 && grid[y][x + 1].placeHolder % 7 != 0)
                        {
                            //spawn door east
                            grid[y][x + 1].placeHolder = grid[y][x + 1].placeHolder * 7;
                            doors++;
                        }
                    }
                }
                if (x == startX && doors < room.numDoors && x > 2)
                {

                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y][x - 1].placeHolder == 0)
                        {
                            grid[y][x - 1].placeHolder = 3;
                            doors++;
                            doorX.insert(doorX.end() - 1, x - 1);
                            doorY.insert(doorY.end() - 1, y);
                        }
                        else if (grid[y][x - 1].placeHolder > 1 && grid[y][x - 1].placeHolder % 3 != 0)
                        {
                            //spawn door east
                            grid[y][x - 1].placeHolder = grid[y][x - 1].placeHolder * 3;
                            doors++;
                        }
                    }

                }
                if (y == startY + (room.sizeY - 1) && doors < room.numDoors && y < 28)
                {

                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y + 1][x].placeHolder == 0)
                        {
                            grid[y + 1][x].placeHolder = 5;
                            doors++;
                            doorX.insert(doorX.end() - 1, x);
                            doorY.insert(doorY.end() - 1, y + 1);
                        }
                        else if (grid[y + 1][x].placeHolder > 1 && grid[y + 1][x].placeHolder % 5 != 0)
                        {
                            //spawn door east
                            grid[y + 1][x].placeHolder = grid[y + 1][x].placeHolder * 5;
                            doors++;
                        }
                    }

                }
                if (y == startY && doors < room.numDoors && y > 2)
                {

                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y - 1][x].placeHolder == 0)
                        {
                            grid[y - 1][x].placeHolder = 2;
                            doors++;
                            doorX.insert(doorX.end() - 1, x);
                            doorY.insert(doorY.end() - 1, y - 1);
                        }
                        else if (grid[y - 1][x].placeHolder > 1 && grid[y - 1][x].placeHolder % 2 != 0)
                        {
                            //spawn door east
                            grid[y - 1][x].placeHolder = grid[y - 1][x].placeHolder * 2;
                            doors++;
                        }
                    }

                }

            }

        }
        if (minDoors > doorPossibilities)
            isOverlap = 1;;
    }
    if (isFailed == 1)
        isOverlap = 0;

    return isOverlap;
}

// Called when the game starts or when spawned
void ARoomGenerator::BeginPlay()
{
	Super::BeginPlay();
    srand((int)time(0));
    //room types
    //could make it where roooms are added after a number of rooms have spawned using a counter
    vector<roomType> allRooms;
    roomType startRoom;
    roomType oneByTwo{ 1, 2, 2 };
    roomType twoByOne{ 2, 1,2 };
    roomType threeByThree{ 3, 3, 3 };
    roomType twoByTwo{ 2, 2, 2 };
    roomType twoByThree{ 2, 3, 3 };
    roomType threeByTwo{ 3, 2, 3 };
    allRooms.push_back(threeByThree);
    allRooms.push_back(twoByThree);
    allRooms.push_back(threeByTwo);
    allRooms.push_back(twoByTwo);
    allRooms.push_back(oneByTwo);
    allRooms.push_back(twoByOne);

    doorY.push_back(15);
    doorX.push_back(15);
    addToGrid(startRoom, 15, 15, 4);
    do
    {
        randomRoom(allRooms);
    } while ((doorX[0] != 15) || (doorY[0] != 15));
}

// Called every frame
void ARoomGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

