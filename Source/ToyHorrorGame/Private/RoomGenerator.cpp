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
    roomType oneByOne{ 1, 1, 4, oneXOne1 };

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
    if ((doorX[0] != mapSize + 2) || (doorY[0] != mapSize + 2))
        randomRoom(allRooms);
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
    if (startX + (room.sizeX - 1) < (((mapSize + 2)*2)-1) && startX > 1 && startY + (room.sizeY - 1) < (((mapSize + 2) * 2) - 1) && startY > 1)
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
                    if (x == startX + (room.sizeX - 1) && doors < room.numDoors && x < ((mapSize +1)*2))
                    {
                        if (grid[y][x + 1].placeHolder != 1)
                            doorPossibilities++;
                    }
                    if (x == startX && doors < room.numDoors && x > 2)
                    {
                        if (grid[y][x - 1].placeHolder != 1)
                            doorPossibilities++;
                    }
                    if (y == startY + (room.sizeY - 1) && doors < room.numDoors && y < ((mapSize + 1) * 2))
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

    AARoom* NewRoom = nullptr;
    vector<FString> roomString;
    

    while (doors < minDoors && isOverlap == 0)
    {
        int doorRatio = 0;
        if (doorPossibilities < room.numDoors)
            doorRatio = 1;
        else
            doorRatio = doorPossibilities / room.numDoors;
        for (int y = startY; y < (startY + room.sizeY); y++)
        {
            for (int x = startX; x < (startX + room.sizeX); x++)
            {
                FString xString = FString::FromInt((x - startX) +1);
                FString yString = FString::FromInt((y - startY) +1);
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
                        roomString.push_back("e" + xString);
                        //spawn door east
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 3 == 0)
                    {
                        roomString.push_back("n" + yString);
                        //spawn door north
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 5 == 0)
                    {
                        roomString.push_back("w" + xString);
                        // spawn door west
                        doors++;
                    }

                    if (grid[y][x].placeHolder % 7 == 0)
                    {
                        roomString.push_back("s" + yString);
                        //spawwn door south
                        doors++;
                    }

                    grid[y][x].placeHolder = 1;

                }

                // chooses whether to spawn door
                if (x == startX + (room.sizeX - 1) && doors < room.numDoors && x < ((mapSize + 1) * 2))
                {
                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y][x + 1].placeHolder == 0)
                        {
                            roomString.push_back("n" + yString);

                            grid[y][x + 1].placeHolder = 7;
                            doors++;
                            doorX.insert(doorX.end() - 1, x + 1);
                            doorY.insert(doorY.end() - 1, y);
                        }
                        else if (grid[y][x + 1].placeHolder > 1 && grid[y][x + 1].placeHolder % 7 != 0)
                        {
                            roomString.push_back("n" + yString);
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
                            roomString.push_back("s" + yString);
                            grid[y][x - 1].placeHolder = 3;
                            doors++;
                            doorX.insert(doorX.end() - 1, x - 1);
                            doorY.insert(doorY.end() - 1, y);
                        }
                        else if (grid[y][x - 1].placeHolder > 1 && grid[y][x - 1].placeHolder % 3 != 0)
                        {
                            roomString.push_back("s" + yString);
                            grid[y][x - 1].placeHolder = grid[y][x - 1].placeHolder * 3;
                            doors++;
                        }
                    }

                }
                if (y == startY + (room.sizeY - 1) && doors < room.numDoors && y < ((mapSize + 1) * 2))
                {

                    int chance = rand() % doorRatio;
                    if (chance == 0)
                    {
                        if (grid[y + 1][x].placeHolder == 0)
                        {
                            roomString.push_back("e" + xString);
                            grid[y + 1][x].placeHolder = 5;
                            doors++;
                            doorX.insert(doorX.end() - 1, x);
                            doorY.insert(doorY.end() - 1, y + 1);
                        }
                        else if (grid[y + 1][x].placeHolder > 1 && grid[y + 1][x].placeHolder % 5 != 0)
                        {
                            roomString.push_back("e" + xString);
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
                            roomString.push_back("w" + xString);
                            grid[y - 1][x].placeHolder = 2;
                            doors++;
                            doorX.insert(doorX.end() - 1, x);
                            doorY.insert(doorY.end() - 1, y - 1);
                        }
                        else if (grid[y - 1][x].placeHolder > 1 && grid[y - 1][x].placeHolder % 2 != 0)
                        {
                            roomString.push_back("w" + xString);
                            grid[y - 1][x].placeHolder = grid[y - 1][x].placeHolder * 2;
                            doors++;
                        }
                    }

                }

            }

        }
        if (minDoors > doorPossibilities)
        {
            minDoors--;
            if(minDoors == 0)
                isOverlap = 1;
        }
            
    }
    if (isFailed == 1)
    {
        isOverlap = 0;
    }
    else if (isOverlap == 0 && isFailed == 0)
    {
        FVector Location((startX * 400.0f)-((mapSize+2)*400), (startY * 400.0f) - ((mapSize + 2) * 400), 0.0f);
        FRotator Rotation(0.0f, 0.0f, 0.0f);
        FActorSpawnParameters SpawnInfo;
        NewRoom = GetWorld()->SpawnActor<AARoom>(room.roomUnreal, Location, Rotation, SpawnInfo);
        roomList.Add(NewRoom);
        roomCount++;
        for (int i = 0; i < roomString.size(); i++)
        {
            if (i == 0)
                NewRoom->door1 = roomString[i];
            if (i == 1)
                NewRoom->door2 = roomString[i];
            if (i == 2)
                NewRoom->door3 = roomString[i];
            if (i == 3)
                NewRoom->door4 = roomString[i];
            if (i == 4)
                NewRoom->door5 = roomString[i];
            if (i == 5)
                NewRoom->door6 = roomString[i];
            if (i == 6)
                NewRoom->door7 = roomString[i];
            if (i == 7)
                NewRoom->door8 = roomString[i];
            if (i == 8)
                NewRoom->door9 = roomString[i];
            if (i == 9)
                NewRoom->door10 = roomString[i];
            if (i == 10)
                NewRoom->door11 = roomString[i];
            if (i == 11)
                NewRoom->door12 = roomString[i];
            if (i == 12)
                NewRoom->door13 = roomString[i];
            if (i == 13)
                NewRoom->door14 = roomString[i];
            if (i == 14)
                NewRoom->door15 = roomString[i];
            if (i == 15)
                NewRoom->door16 = roomString[i];
            if (i == 16)
                NewRoom->door17 = roomString[i];
            if (i == 17)
                NewRoom->door18 = roomString[i];
            if (i == 18)
                NewRoom->door19 = roomString[i];
            if (i == 19)
                NewRoom->door20 = roomString[i];
        }
        
    }
    if(NewRoom)
        NewRoom->isPlaced = 1;
    return isOverlap;
}

bool ARoomGenerator::isBigEnough()
{
    if (startSpawn)
    {
        startSpawn = 0;
        roomType oneByTwo{ 1, 2, 2, oneXTwo };
        roomType twoByOne{ 2, 1, 2, twoXOne };
        roomType oneByThree{ 1, 3, 2, oneXThree };
        roomType threeByOne{ 3, 1, 2, threeXOne };
        roomType threeByTwo{ 3, 2, 3, threeXTwo1 };
        roomType threeByTwo1{ 3, 2, 3, threeXTwo2 };
        roomType twoByThree{ 2, 3, 3, twoXThree1 };
        roomType twoByThree1{ 2, 3, 3, twoXThree2 };
        roomType startRoom{ 3, 3, 4, roomStart };
        roomType threeByThree{ 3, 3, 3, threeXThree1 };
        roomType threeByThree1{ 3, 3, 3, threeXThree2 };
        roomType twoByTwo{ 2, 2, 2, twoXTwo };
        roomType oneByOne{ 1, 1, 2, oneXOne1 };
        roomType oneByOne1{ 1, 1, 2, oneXOne2 };
        roomType oneByOne2{ 1, 1, 2, oneXOne3 };
        roomType oneByOne3{ 1, 1, 2, oneXOne4 };
        roomType oneByOne4{ 1, 1, 2, oneXOne5 };
        roomType oneByOne5{ 1, 1, 2, oneXOne6 };
        roomType oneByOne6{ 1, 1, 2, oneXOne7 };
        roomType fiveByFive{ 5, 5, 3, fiveXFive1 };
        roomType fiveByFive1{ 5, 5, 3, fiveXFive2 };
        allRooms.push_back(threeByThree);
        allRooms.push_back(threeByThree1);
        allRooms.push_back(threeByThree);
        allRooms.push_back(threeByThree1);
        allRooms.push_back(threeByThree);
        allRooms.push_back(threeByThree1);
        allRooms.push_back(threeByThree);
        allRooms.push_back(threeByThree1);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(twoByTwo);
        allRooms.push_back(oneByOne);
        allRooms.push_back(oneByOne1);
        allRooms.push_back(oneByOne2);
        allRooms.push_back(oneByOne3);
        allRooms.push_back(oneByOne4);
        allRooms.push_back(oneByOne5);
        allRooms.push_back(oneByOne6);
        allRooms.push_back(twoByThree);
        allRooms.push_back(threeByTwo);
        allRooms.push_back(twoByThree1);
        allRooms.push_back(threeByTwo1);
        allRooms.push_back(twoByThree);
        allRooms.push_back(threeByTwo);
        allRooms.push_back(twoByThree1);
        allRooms.push_back(threeByTwo1);
        allRooms.push_back(oneByTwo);
        allRooms.push_back(twoByOne);
        allRooms.push_back(oneByTwo);
        allRooms.push_back(twoByOne);
        allRooms.push_back(oneByTwo);
        allRooms.push_back(oneByTwo);
        allRooms.push_back(twoByOne);
        allRooms.push_back(twoByOne);
        allRooms.push_back(oneByThree);
        allRooms.push_back(threeByOne);
        allRooms.push_back(oneByThree);
        allRooms.push_back(threeByOne);
        allRooms.push_back(oneByThree);
        allRooms.push_back(threeByOne);
        allRooms.push_back(oneByThree);
        allRooms.push_back(threeByOne);
        allRooms.push_back(fiveByFive);
        allRooms.push_back(fiveByFive1);
        allRooms.push_back(fiveByFive);
        allRooms.push_back(fiveByFive1);
        allRooms.push_back(fiveByFive);
        allRooms.push_back(fiveByFive1);
        allRooms.push_back(fiveByFive);
        allRooms.push_back(fiveByFive1);
        doorY.push_back(mapSize + 2);
        doorX.push_back(mapSize + 2);
        addToGrid(startRoom, mapSize + 1, mapSize + 1, 4);
        //hallways around startRoom
        //addToGrid(oneByThree, mapSize + 2, mapSize + 3, 2);
        //addToGrid(threeByOne, mapSize + 3, mapSize + 2, 2);
        //addToGrid(oneByThree, mapSize + 2, mapSize - 1, 2);
        //addToGrid(threeByOne, mapSize - 1, mapSize + 2, 2);
        randomRoom(allRooms);


        if (roomList.Num() < (mapSize*mapSize))
        {
            for (int i = 0; roomList.Num() > i; i++)
            {
                roomList[i]->Destroy();
            }
            roomList.Empty();
            isSize = 0;
        }
        else
            isSize = 1;
    }
    return isSize;
}

// Called when the game starts or when spawned
void ARoomGenerator::BeginPlay()
{
	Super::BeginPlay();
    srand((int)time(0));
    //room types
    //could make it where roooms are added after a number of rooms have spawned using a counter
    
    
}

// Called every frame
void ARoomGenerator::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

   
    
}
