#include "CharactersBase.h"
#include "Camera/CameraComponent.h"

ACharactersBase::ACharactersBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Camera = CreateAbstractDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));
    Camera->SetupAttachment(RootComponent);
    Camera->bUsePawnControlRotation = true;
}

void ACharactersBase::BeginPlay()
{
    Super::BeginPlay();
}

void ACharactersBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ACharactersBase::death()
{
}

void ACharactersBase::MoveXAxis(float InputValue)
{
}

void ACharactersBase::MoveYAxis(float InputValue)
{
}
