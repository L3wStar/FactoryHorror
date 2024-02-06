// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <ctime>



#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoomGenerator.generated.h"

using namespace std;
class coordinateType
{
public:
    int placeHolder = 0;

    coordinateType()
    {
        placeHolder = 0;
    }
    coordinateType(int placeHolder)
    {
        this->placeHolder = placeHolder;
    }
};
class roomType
{
public:
    int numDoors = 0;
    int sizeX = 1;
    int sizeY = 1;
    vector<coordinateType> wallType;
    roomType(int sizeX, int sizeY, int numDoors)
    {
        this->sizeX = sizeX;
        this->sizeY = sizeY;
        this->numDoors = numDoors;

        coordinateType newWall;
        for (int y = 0; y < sizeY; y++)
        {
            for (int x = 0; x < sizeX; x++)
            {
                newWall.placeHolder = 1;
                wallType.push_back(newWall);
            }
        }
    }
    roomType()
    {
        coordinateType newWall = -1;
        wallType.push_back(newWall);
        numDoors = 4;
    }

};



UCLASS()
class TOYHORRORGAME_API ARoomGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARoomGenerator();

    coordinateType grid[31][31];
    vector<int> doorX;
    vector<int> doorY;
    roomType oneByOne{ 1, 1, 1 };

    void randomRoom(vector<roomType> rooms);
    int addToGrid(roomType room, int startX, int startY, int minDoors);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
