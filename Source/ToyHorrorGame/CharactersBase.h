#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include <GameFramework/SpringArmComponent.h>
#include "Camera/CameraComponent.h"
#include "CharactersBase.generated.h"


UCLASS()
class TOYHORRORGAME_API ACharactersBase : public ACharacter
{
    GENERATED_BODY()

public:
    ACharactersBase();

    // Sensitivity and FOV variables
    UPROPERTY(EditAnywhere, Category = "Camera")
    float CameraSensitivity = 20.0f;

    UPROPERTY(EditAnywhere, Category = "Camera")
    float DefaultFOV = 90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
    float Health;
    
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

    /* camera boom */
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
    USpringArmComponent* SpringArmComp;

    // Camera component for the player's viewpoint.
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
    class UCameraComponent* mainCamera;

protected:


    float LastLandedTime = 0.0f; // Variable to store the time when the character last landed




    // Function to set sensitivity
    UFUNCTION(BlueprintCallable, Category = "Camera")
    void SetCameraSensitivity(float NewSensitivity);

    UFUNCTION(BlueprintCallable, Category = "Camera")
    float GetCameraSensitivity();

    // Function to set FOV
    UFUNCTION(BlueprintCallable, Category = "Camera")
    void SetFOV(float NewFOV);

    // Function to handle looking around.
    virtual void Look(const FInputActionValue& InputValue);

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

    // Function to handle crouching.
    virtual void startCrouch(const FInputActionValue& InputValue);
    virtual void endCrouch(const FInputActionValue& InputValue);


    //Handle Jump
    virtual void startJump(const FInputActionValue& InputValue);
    virtual void endJump(const FInputActionValue& InputValue);
    void Landed(const FHitResult& Hit);
    bool bJustJumpedBeforeLanding = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    bool hasLooped = false;

    FVector jumpDirection = FVector::UpVector;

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
    bool bIsJumping;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    bool bIsCrouching;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float walkSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float crouchSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float jumpStrength;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float runSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float bHopSpeed;

    float currentDeltaTime; // Declare a member variable to store delta time

  

};
