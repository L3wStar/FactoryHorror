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

void ACharactersBase::EnhancedInputMove(const FInputActionValue& Value)
{
    const FVector2D moveVector = Value.Get<FVector2D>();
    const FRotator moveRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

    if (moveVector.X > 0.05f || moveVector.X < -0.05F)
    {
        const FVector directionVector = moveRotation.RotateVector(FVector::RightVector);
        AddMovementInput(directionVector, moveVector.X);
    }

    if (moveVector.Y > 0.05f || moveVector.Y < -0.05F)
    {
        const FVector directionVector = moveRotation.RotateVector(FVector::RightVector);
        AddMovementInput(directionVector, moveVector.Y);
    }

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

    UEnhancedInputComponent* enhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);

    enhancedInputComponent->BindAction(inputToMove, ETriggerEvent::Triggered, this, &ACharactersBase::EnhancedInputMove);
}

/////////////////////////////////////////////////////////
////////                                         ////////
/////////////////////////////////////////////////////////

