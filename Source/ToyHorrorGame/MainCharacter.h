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

        void MoveXAxis(float InputValue) override;
        void MoveYAxis(float InputValue) override;
protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
        class USkeletalMeshComponent* MainCharacterMesh;

private:
    UPROPERTY()
        UInputComponent* PlayerInputComponent;


};
