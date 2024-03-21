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

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
        class USkeletalMeshComponent* MainCharacterMesh;

private:

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

protected:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
