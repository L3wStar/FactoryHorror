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
{
    // Enables the actor to tick every frame.
    PrimaryActorTick.bCanEverTick = true;

    // Create and initialize the CameraComponent. This camera will be the player's eyes in the game.
    Camera = CreateAbstractDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));
    // Attaches the camera to the RootComponent of the character, so it follows the character's movement.
    Camera->SetupAttachment(RootComponent);
    // The camera's rotation will follow the controller's rotation (e.g., mouse movement).
    Camera->bUsePawnControlRotation = true;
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
            Subsystem->AddMappingContext(inputMapping, 0);
        }
    }


    // Bind the jump action. When the "Jump" input is pressed, the ACharactersBase::Jump function is called.
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharactersBase::Jump);

    // Attempt to cast the PlayerInputComponent to UEnhancedInputComponent, which supports enhanced input actions.
    if (UEnhancedInputComponent* enhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Bind the enhanced input actions to their respective functions.
        // These bindings listen for Triggered events and then call the respective methods.
        enhancedInputComponent->BindAction(inputToMovement, ETriggerEvent::Triggered, this, &ACharactersBase::Move);
        enhancedInputComponent->BindAction(inputToLooking, ETriggerEvent::Triggered, this, &ACharactersBase::Look);
        enhancedInputComponent->BindAction(inputToJumping, ETriggerEvent::Triggered, this, &ACharactersBase::Jump);
        enhancedInputComponent->BindAction(inputToMovement, ETriggerEvent::Triggered, this, &ACharactersBase::Slide);
        enhancedInputComponent->BindAction(inputToLooking, ETriggerEvent::Triggered, this, &ACharactersBase::Crouch);
        enhancedInputComponent->BindAction(inputToJumping, ETriggerEvent::Triggered, this, &ACharactersBase::Sprint);
    }

    
}


// Function to handle movement based on input values. This translates input into character movement.
void ACharactersBase::Move(const FInputActionValue& InputValue)
{
    // Extract the 2D vector from the input value.
    FVector2D InputVector = InputValue.Get<FVector2D>();

    // Ensure the character has a valid controller before proceeding.
    if (IsValid(Controller))
    {
        // Get the controller's rotation, but zero out pitch and roll for pure yaw movement.
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        // Calculate forward and right direction vectors based on the yaw rotation.
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetScaledAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetScaledAxis(EAxis::Y);

        // Add movement input along the forward and right directions, scaled by the input vector.
        AddMovementInput(ForwardDirection, InputVector.Y);
        AddMovementInput(RightDirection, InputVector.X);
    }
}

// Function to handle looking around based on input values. This adjusts the camera's/viewpoint's rotation.
void ACharactersBase::Look(const FInputActionValue& InputValue)
{
    // Extract the 2D vector from the input value, representing yaw and pitch changes.
    FVector2D InputVector = InputValue.Get<FVector2D>();

    // Ensure the character has a valid controller before adjusting look direction.
    if (IsValid(Controller))
    {
        // Add yaw (horizontal rotation) input based on the X component of the input vector.
        AddControllerYawInput(InputVector.X);
        // Add pitch (vertical rotation) input based on the Y component of the input vector.
        AddControllerPitchInput(InputVector.Y);
    }
}


void ACharactersBase::Sprint(const FInputActionValue& InputValue)
{
    // Assuming SprintMultiplier is a variable in your character class.
    const float SprintMultiplier = 1.7f;
    float OriginalMaxWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;

    // Toggle sprinting state when the sprint key is pressed.
    if (InputValue.Get<float>() > 0.0f)
    {
        isSprinting = !isSprinting; // Toggle sprinting state
    }

    // Update character's movement speed based on sprinting state.
    if (isSprinting)
    {
        // Increase the character's movement speed when sprinting.
        GetCharacterMovement()->MaxWalkSpeed *= SprintMultiplier;
    }
    else
    {
        // Restore the character's movement speed to the original max walk speed when not sprinting.
        GetCharacterMovement()->MaxWalkSpeed = OriginalMaxWalkSpeed;
    }
}








void ACharactersBase::Crouch(const FInputActionValue& InputValue)
{
}

void ACharactersBase::Slide(const FInputActionValue& InputValue)
{
}
