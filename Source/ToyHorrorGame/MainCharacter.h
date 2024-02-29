#pragma once

#include "CoreMinimal.h"
#include "CharactersBase.h"
#include "MainCharacter.generated.h"

UCLASS()
class TOYHORRORGAME_API AMainCharacter : public ACharactersBase
{
    GENERATED_BODY()

public:
    AMainCharacter();

        void death() override;

protected:
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable)
        void MoveHead(float Rate);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
        class USkeletalMeshComponent* MainCharacterMesh;

    // Mouse movement sensitivity for turning and looking up
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mouse")
        float baseMouseSensitivity = 45.0f;

private:
    UPROPERTY()
        UInputComponent* PlayerInputComponent;
};
