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
    // Always call the base class SetupPlayerInputComponent first!
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Attempt to get the APlayerController from the Controller property.
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        // Attempt to get the UEnhancedInputLocalPlayerSubsystem for the current player.
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            // Add the input mapping context with a priority of 0.
            // Ensure you have a valid reference to your inputMappingContext variable here.
            Subsystem->AddMappingContext(InputMapping, 0);
        }
    }

    // Attempt to cast the PlayerInputComponent to UEnhancedInputComponent, which supports enhanced input actions.
    if (UEnhancedInputComponent* enhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Bind the enhanced input actions to their respective functions.
        // These bindings listen for Triggered events and then call the respective methods.
        enhancedInputComponent->BindAction(InputToMovement, ETriggerEvent::Triggered, this, &ACharactersBase::Move);
        enhancedInputComponent->BindAction(InputToLooking, ETriggerEvent::Triggered, this, &ACharactersBase::Look);
        enhancedInputComponent->BindAction(InputToJumping, ETriggerEvent::Triggered, this, &ACharactersBase::Jump);
        enhancedInputComponent->BindAction(InputToCrouchSlide, ETriggerEvent::Triggered, this, &ACharactersBase::Crouch);
        enhancedInputComponent->BindAction(InputToSprinting, ETriggerEvent::Triggered, this, &ACharactersBase::Sprint);
    }

    
}


void ACharactersBase::Sprint(const FInputActionValue& InputValue)
{
}

void ACharactersBase::Look(const FInputActionValue& InputValue)
{
}

void ACharactersBase::Crouch(const FInputActionValue& InputValue)
{
}

void ACharactersBase::Move(const FInputActionValue& InputValue)
{
}
   






