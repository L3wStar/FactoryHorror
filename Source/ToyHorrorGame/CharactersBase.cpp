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
    : currentDeltaTime(0.0f) // Initialize CurrentDeltaTime to zero
{
    // Enables the actor to tick every frame.
    PrimaryActorTick.bCanEverTick = true;

    // Create and initialize the CameraComponent. This camera will be the player's eyes in the game.
    Camera = CreateAbstractDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));

    // Attaches the camera to the RootComponent of the character, so it follows the character's movement.
    Camera->SetupAttachment(RootComponent);

    // The camera's rotation will follow the controller's rotation (e.g., mouse movement).
    Camera->bUsePawnControlRotation = true;

    // enable crouching
    if (GetMovementComponent())
    {
        GetMovementComponent()->GetNavAgentPropertiesRef().bCanCrouch = true;
    }

}
// Called when the game starts or when the character is spawned.
void ACharactersBase::BeginPlay()
{
    // Always call the base class BeginPlay first!
    Super::BeginPlay();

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
    currentDeltaTime = DeltaTime;

    UpdateStamina();

   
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
        Input->BindAction(InputToSprinting, ETriggerEvent::Triggered, this, &ACharactersBase::startSprint);
        Input->BindAction(InputToSprinting, ETriggerEvent::Completed, this, &ACharactersBase::endSprint);
        Input->BindAction(InputToJumping, ETriggerEvent::Triggered, this, &ACharactersBase::startJump);
        Input->BindAction(InputToJumping, ETriggerEvent::Completed, this, &ACharactersBase::endJump);
        Input->BindAction(InputToCrouchSlide, ETriggerEvent::Triggered, this, &ACharactersBase::startCrouch);
        Input->BindAction(InputToCrouchSlide, ETriggerEvent::Completed, this, &ACharactersBase::endCrouch);
        Input->BindAction(InputToLooking, ETriggerEvent::Triggered, this, &ACharactersBase::Look);
    }
}


//Running
void ACharactersBase::startSprint(const FInputActionValue& InputValue)
{
    if (bHasStamina && !bIsCrouching)
    {
        GetCharacterMovement()->MaxWalkSpeed = runSpeed;

        if(GetVelocity().Size() >= 0.5)
        {
            bIsRunning = true;
        }
        else
        {
            bIsRunning = false;
        }
    }

}

void ACharactersBase::endSprint(const FInputActionValue& InputValue)
{
    GetCharacterMovement()->MaxWalkSpeed = walkSpeed;
    bIsRunning = false;
}

void ACharactersBase::UpdateStamina()
{
    if (bIsRunning)
    {
        currentStamina -= staminaDrainTime;
        currentRefillDelayTime = delayBeforeRefill;
    }

    if (!bIsRunning && currentStamina < maxStamina)
    {
        if (currentStamina <= 0)
        {
            // Check if the player is moving
            if (GetVelocity().Size() >= 0.5)
            {
                currentRefillDelayTime--;
                if (currentRefillDelayTime <= 0)
                {
                    currentStamina += staminaRefillTimeMoving;
                }
            }
            else
            {
                currentRefillDelayTime--;
                if (currentRefillDelayTime <= 0)
                {
                    currentStamina += staminaRefillTime;
                }

            }
        } else
        {
            if (GetVelocity().Size() >= 0.5)
            {
              currentStamina += staminaRefillTimeMoving;
            }
            else
            {
                    currentStamina += staminaRefillTime;
            }
        }

    }

    if (currentStamina <= 0)
    {
        bHasStamina = false;
        endSprint(false);
    }
    else
    {
        bHasStamina = true;
    }

}

// Movements
void ACharactersBase::startCrouch(const FInputActionValue& InputValue)
{
    bIsCrouching = true;
    GetCharacterMovement()->MaxWalkSpeed = crouchSpeed;
    Crouch();
    bIsRunning = false;

}

void ACharactersBase::endCrouch(const FInputActionValue& InputValue)
{
    bIsCrouching = false;
    GetCharacterMovement()->MaxWalkSpeed = walkSpeed;
    UnCrouch();
}

void ACharactersBase::Move(const FInputActionValue& InputValue)
{
    FVector2D InputVector = InputValue.Get<FVector2D>();

    if (IsValid(Controller))
    {
        // Forward Direction
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // Add Movement
        AddMovementInput(ForwardDirection, InputVector.Y);
        AddMovementInput(RightDirection, InputVector.X);
    }
}

void ACharactersBase::Look(const FInputActionValue& InputValue)
{
    FVector2D InputVector = InputValue.Get<FVector2D>();

    if (IsValid(Controller))
    {
        // Handle Mouse Input for Camera
        AddControllerYawInput(InputVector.X);
        AddControllerPitchInput(InputVector.Y);

    }
}








void ACharactersBase::startJump(const FInputActionValue& InputValue)
{
    // Call the base class jump function
    Super::Jump();

    // Set the hop speed when the player jumps
    if (!hasLooped)
    {
        bHopSpeed = walkSpeed;
    }
    else
    {
        bHopSpeed += bHopSpeed * 1.2f; // Increase by 1.7
        GetCharacterMovement()->MaxWalkSpeed = bHopSpeed;
    }

    // Increase air control for smoother movement while jumping
    GetCharacterMovement()->AirControl = 2.0f; // You can adjust this value as needed

}

void ACharactersBase::endJump(const FInputActionValue& InputValue)
{
    // Call the base class stop jump function
    Super::StopJumping();
}

void ACharactersBase::Landed(const FHitResult& Hit)
{
    Super::Landed(Hit);

    // Check if LastLandedTime has reached or gone below 0
    if (LastLandedTime <= 0.0f)
    {
        // If LastLandedTime has reached or gone below 0, reset it to 100.5 seconds
        LastLandedTime = 100.5f;
    }

    // Check if the player jumps again within the window
    if (LastLandedTime <= 0.0f)
    {
        // If the player jumps again within the window, increase bHopSpeed by 10%
        bHopSpeed += bHopSpeed * 1.1f;
        hasLooped = true;
    }
    else
    {
        // If the player doesn't jump again within the window, reset bHopSpeed and hasLooped
        bHopSpeed = 0.0f;
        hasLooped = false;
        GetCharacterMovement()->AirControl = 0.0f;
    }
}

