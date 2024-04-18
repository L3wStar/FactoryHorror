#include "CharactersBase.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Math/RotationMatrix.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInput/Public/EnhancedInputComponent.h"

// Constructor for ACharactersBase. This is called when an instance of the class is created.
ACharactersBase::ACharactersBase()
    : CurrentDeltaTime(0.0f) // Initialize CurrentDeltaTime to zero
{
    // Enables the actor to tick every frame.
    PrimaryActorTick.bCanEverTick = true;

    // Create and initialize the CameraComponent. This camera will be the player's eyes in the game.
    Camera = CreateAbstractDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));

    // Attaches the camera to the RootComponent of the character, so it follows the character's movement.
    Camera->SetupAttachment(RootComponent);

    // The camera's rotation will follow the controller's rotation (e.g., mouse movement).
    Camera->bUsePawnControlRotation = true;

    GroundFriction = 1.0f; // Adjust as needed

    BunnyhopMultiplier = 1.0f; // Adjust as needed

    bIsBunnyhopping = false;

}


// Called when the game starts or when the character is spawned.
void ACharactersBase::BeginPlay()
{
    // Always call the base class BeginPlay first!
    Super::BeginPlay();

    //Add inputMappinhg

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        // get local player subsystem
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            //add context
            Subsystem->AddMappingContext(InputMapping, 0);

        }
    }
}

// Called every frame.
void ACharactersBase::Tick(float DeltaTime)
{
    // Always call the base class Tick to ensure any parent class logic is executed.
    Super::Tick(DeltaTime);

    // Store the current delta time
    CurrentDeltaTime = DeltaTime;
}

// Placeholder for a death function. Define what happens when the character dies inside this function.
void ACharactersBase::death()
{
    // Death logic goes here.
}


// Setup player input bindings. This function is overridden from ACharacter.
void ACharactersBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Input->BindAction(InputToMovement, ETriggerEvent::Triggered, this, &ACharactersBase::Move);
        Input->BindAction(InputToSprinting, ETriggerEvent::Triggered, this, &ACharactersBase::StartSprint);
        Input->BindAction(InputToSprinting, ETriggerEvent::Completed, this, &ACharactersBase::EndSprint);
        Input->BindAction(InputToJumping, ETriggerEvent::Triggered, this, &ACharactersBase::Jump);
        Input->BindAction(InputToCrouchSlide, ETriggerEvent::Triggered, this, &ACharactersBase::Crouch);
        Input->BindAction(InputToLooking, ETriggerEvent::Triggered, this, &ACharactersBase::Look);
    }
}


void ACharactersBase::StartSprint(const FInputActionValue& InputValue)
{
    GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
}

void ACharactersBase::EndSprint(const FInputActionValue& InputValue)
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

}

void ACharactersBase::Crouch(const FInputActionValue& InputValue)
{
}

void ACharactersBase::Jump(const FInputActionValue& InputValue)
{
    ACharacter::Jump();
}


void ACharactersBase::Move(const FInputActionValue& InputValue)
{
    FVector2D InputVector = InputValue.Get<FVector2D>();

    if (IsValid(Controller))
    {
        //Forward Dir
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        //Add Movement
        AddMovementInput(ForwardDirection, InputVector.Y);
        AddMovementInput(RightDirection, InputVector.X);


    }
}

void ACharactersBase::Look(const FInputActionValue& InputValue)
{
    FVector2D InputVector = InputValue.Get<FVector2D>();

    if (IsValid(Controller))
    {
        AddControllerYawInput(InputVector.X);
        AddControllerPitchInput(InputVector.Y);
    }

}







