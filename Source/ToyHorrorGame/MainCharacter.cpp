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

void AMainCharacter::death()
{
    
}


void ACharactersBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAxis("MoveF&B", this, &ACharactersBase::MoveXAxis);
    PlayerInputComponent->BindAxis("MoveL&R", this, &ACharactersBase::MoveYAxis);


}

void AMainCharacter::MoveXAxis(float InputValue)
{
    FVector ForwardDirection = GetActorForwardVector();
    AddMovementInput(ForwardDirection, InputValue);
}

void AMainCharacter::MoveYAxis(float InputValue)
{
    FVector RightDirection = GetActorRightVector();
    AddMovementInput(RightDirection, InputValue);
}
