#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "CharactersBase.generated.h"

UCLASS()
class TOYHORRORGAME_API ACharactersBase : public ACharacter
{
    GENERATED_BODY()

public:
    ACharactersBase();

protected:
    virtual void BeginPlay() override;

    FTimerHandle TimerHandle_Delay; // Declare TimerHandle_Delay as a private member variable};

    // Function to handle the character's death logic.
    UFUNCTION(BlueprintCallable, Category = "Character")
    virtual void death();

    // Called every frame.
    virtual void Tick(float DeltaTime) override;

    // Sets up player input components.
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


protected:

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
    float Health;

    // Camera component for the player's viewpoint.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
    class UCameraComponent* Camera;

    // Input mapping context for enhanced input.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputMappingContext* InputMapping;

    // Input actions for various character actions.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputAction* InputToJumping;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputAction* InputToMovement;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputAction* InputToLooking;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputAction* InputToSprinting;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    class UInputAction* InputToCrouchSlide;


    // Function to handle character movement.
    virtual void Move(const FInputActionValue& InputValue);

    // Function to handle looking around.
    virtual void Look(const FInputActionValue& InputValue);

    // Function to handle crouching.
    virtual void startCrouch(const FInputActionValue& InputValue);
    virtual void endCrouch(const FInputActionValue& InputValue);


    //Handle Jump
    virtual void Jump(const FInputActionValue& InputValue);

    // Function to handle sprinting.
    virtual void startSprint(const FInputActionValue& InputValue);
    virtual void endSprint(const FInputActionValue& InputValue);
   // virtual void SetHasStaminaTrue();

  
    //Stamina
    virtual void UpdateStamina();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float maxStamina;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float currentStamina;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float staminaDrainTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float staminaRefillTime;

     UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float staminaRefillTimeMoving;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
    float delayBeforeRefill;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    float currentRefillDelayTime;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    bool bHasStamina;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    bool bIsRunning;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    bool bIsCrouching;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float walkSpeed;

      UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float crouchSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float runSpeed;

    // Example declaration of Acceleration as a member variable of the ACharactersBase class.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float acceleration; // Example value, adjust as needed

    // Example declaration of AccelerationMagnitude as a member variable of the ACharactersBase class.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float accelerationMagnitude; // Example value, adjust as needed

    // Example declaration of Angle as a member variable of the ACharactersBase class.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float angle = 45.0f; // Example value, adjust as needed

    float currentDeltaTime; // Declare a member variable to store delta time

    bool bIsBunnyhopping;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float groundFriction;

    // Initialize BunnyhopMultiplier to a default value
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float bunnyhopMultiplier;


};
