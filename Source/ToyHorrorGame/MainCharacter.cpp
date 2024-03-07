#include "MainCharacter.h"
#include "Components/InputComponent.h" 


AMainCharacter::AMainCharacter()
    : ACharactersBase() 
{
    Health = 100;
   // baseMouseSensitivity = 45.0f;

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
