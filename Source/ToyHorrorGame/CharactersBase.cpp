#include "CharactersBase.h"

ACharactersBase::ACharactersBase()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ACharactersBase::BeginPlay()
{
    Super::BeginPlay();
}

void ACharactersBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ACharactersBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACharactersBase::death()
{
}
