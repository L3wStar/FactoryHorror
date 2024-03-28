#include "MainCharacter.h"
#include "Components/InputComponent.h" 
#include <EnhancedInputComponent.h>


AMainCharacter::AMainCharacter()
    : ACharactersBase() 
{
    Health = 100;
    Stamina = 100;

   // baseMouseSensitivity = 45.0f;

}

void AMainCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
    // Call the parent implementation to ensure any base class bindings are set up.
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Bind enhanced input actions to functions.
    if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Input->BindAction(inputToMovement, ETriggerEvent::Triggered, this, &AMainCharacter::Move);
        Input->BindAction(inputToLooking, ETriggerEvent::Triggered, this, &AMainCharacter::Look);
        //Input->BindAction(inputToJumping, ETriggerEvent::Triggered, this, &AMainCharacter::Jump);
    }
}

void AMainCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AMainCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime); // Call the base class Tick
    // Additional Tick logic for AMainCharacter
}

void AMainCharacter::death()
{
    
}
