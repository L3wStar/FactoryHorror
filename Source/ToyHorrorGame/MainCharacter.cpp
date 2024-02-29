#include "MainCharacter.h"
#include "Components/InputComponent.h" 


AMainCharacter::AMainCharacter()
    : ACharactersBase() 
{
    Health = 100;
}

void AMainCharacter::BeginPlay()
{
    Super::BeginPlay();

    PlayerInputComponent->BindAxis("MoveHead", this, &AMainCharacter::MoveHead);
}

void AMainCharacter::death()
{
    
}

void AMainCharacter::MoveHead(float Rate)
{
    // Calculate delta rotation based on mouse input
    FRotator DeltaRotation(Rate * baseMouseSensitivity * GetWorld()->GetDeltaSeconds(), Rate * baseMouseSensitivity * GetWorld()->GetDeltaSeconds(), 0);

    // Rotate the head mesh or bone directly
    MainCharacterMesh->AddLocalRotation(DeltaRotation);
}
