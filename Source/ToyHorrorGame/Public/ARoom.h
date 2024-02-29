// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include <string>
#include <vector>
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ARoom.generated.h"

UCLASS()
class TOYHORRORGAME_API AARoom : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AARoom();
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door1 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door2 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door3 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door4 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door5 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door6 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door7 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door8 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door9 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door10 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door11 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door12 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door13 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door14 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door15 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door16 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door17 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door18 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door19 = "";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString door20 = "";







	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		bool isPlaced = 0;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
