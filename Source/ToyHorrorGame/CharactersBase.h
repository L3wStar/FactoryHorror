#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharactersBase.generated.h"

UCLASS()
class TOYHORRORGAME_API ACharactersBase : public ACharacter
{
    GENERATED_BODY()

public:
    ACharactersBase();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent);

    UFUNCTION(BlueprintCallable, Category = "Character")
        virtual void death();

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
        float Health;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
        class UCameraComponent* Camera;

    virtual void MoveXAxis(float InputValue);
    virtual void MoveYAxis(float InputValue);

};
