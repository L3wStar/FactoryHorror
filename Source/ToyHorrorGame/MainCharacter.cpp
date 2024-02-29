#include "MainCharacter.h"
#include "Components/InputComponent.h" 


AMainCharacter::AMainCharacter()
    : ACharactersBase() 
{
    Health = 100;
    baseMouseSensitivity = 45.0f;

}

void AMainCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Bind input actions
    BindInputActions();
}

void AMainCharacter::death()
{
    
}

void AMainCharacter::MoveHead(float Rate)
{
    // Calculate delta rotation based on mouse input
    FRotator DeltaRotation(0, Rate * baseMouseSensitivity * GetWorld()->GetDeltaSeconds(), 0);

    // Apply rotation to the controller
    AddControllerYawInput(DeltaRotation.Yaw);
}

void AMainCharacter::BindInputActions()
{
    // Check if PlayerInputComponent is valid
    if (PlayerInputComponent)
    {
        // Bind MoveHead axis
        PlayerInputComponent->BindAxis("MoveHead", this, &AMainCharacter::MoveHead);
    }
}