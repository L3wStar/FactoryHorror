// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <ctime>

#include "EngineUtils.h"
#include "ARoom.h"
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
    TSubclassOf<AARoom> roomUnreal;
    roomType(int sizeX, int sizeY, int numDoors, TSubclassOf<AARoom> roomUnreal)
    {
        this->sizeX = sizeX;
        this->sizeY = sizeY;
        this->numDoors = numDoors;
        this->roomUnreal = roomUnreal;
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

    vector<roomType> allRooms;
    coordinateType grid[103][103];
    vector<int> doorX;
    vector<int> doorY;
  
    TArray<AActor*> roomList;
    void randomRoom(vector<roomType> rooms);
    
    int addToGrid(roomType room, int startX, int startY, int minDoors);

    UFUNCTION(BlueprintCallable)
    bool isBigEnough();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    bool isSize = 0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    bool startSpawn = 0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    int roomCount = 0;

    //variants
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        int mapSize = 13;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> roomStart;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne2;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne3;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne4;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne5;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne6;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXOne7;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> twoXTwo;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> threeXThree1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> threeXThree2;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> twoXThree1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> twoXThree2;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> threeXTwo1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> threeXTwo2;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXTwo;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> twoXOne;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> threeXOne;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> oneXThree;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> fiveXFive1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
        TSubclassOf<AARoom> fiveXFive2;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
