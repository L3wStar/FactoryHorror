#include "CharactersBase.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInput/Public/EnhancedInputComponent.h"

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
{}

void ACharactersBase::SetupPlayerInputComponent(UInputComponent * PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharactersBase::Jump);
}

/////////////////////////////////////////////////////////
////////                                         ////////
/////////////////////////////////////////////////////////

