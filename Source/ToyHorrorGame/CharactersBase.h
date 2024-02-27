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

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
    virtual void death();

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
        float Health;

};
