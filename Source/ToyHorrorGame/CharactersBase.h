#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputAction.h"
#include "CharactersBase.generated.h"

UCLASS()
class TOYHORRORGAME_API ACharactersBase : public ACharacter
{
    GENERATED_BODY()

public:
    ACharactersBase();

protected:
    virtual void BeginPlay() override;

    virtual void EnhancedInputMove(const FInputActionValue& Value);


public:
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Character")
        virtual void death();

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
        float Health;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
        class UCameraComponent* Camera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enhanced Input")
        UInputMappingContext* inputMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enhanced Input")
        UInputAction* inputToJump;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enhanced Input")
        UInputAction* inputToMove;
};
