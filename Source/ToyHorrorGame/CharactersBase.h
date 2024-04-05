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

    // Declares a new character class for your game. This class is derived from ACharacter,
    // which is the base class for character entities in Unreal Engine.

public:
    // Constructor for the character class. Initializes default values.
    ACharactersBase();

protected:
    // Called when the game starts or when the character is spawned.
    virtual void BeginPlay() override;

    bool isSprinting = false;

public:
    // Called every frame. DeltaTime is the time elapsed since the last frame.
    virtual void Tick(float DeltaTime) override;

    // This function is intended to handle the character's death logic.
    UFUNCTION(BlueprintCallable, Category = "Character")
    virtual void death();

    // Sets up player input components. This is where you bind input events to functions.
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent);

protected:
    // Health property of the character. Editable in the Unreal Editor and readable in Blueprints.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health", meta = (AllowPrivateAccess = "true"))
    float Health;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
    float Stamina;

    // This camera is typically used to control the player's viewpoint.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
    class UCameraComponent* Camera;


    // Allows for binding actions like jumping, moving, looking, etc.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputMappingContext* inputMapping;

    // Input action for jumping. Configurable.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToJumping;

    // Input action for movement. This allows the character to move around in the game world.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToMovement;

    // Input action for looking around. This changes the direction the character is facing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToLooking;

    // Input action for looking around. This changes the direction the character is facing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToSprinting;

    // Input action for looking around. This changes the direction the character is facing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToCrouching;

    // Input action for looking around. This changes the direction the character is facing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnhancedInput")
    UInputAction* inputToSliding;


    // into character movement, typically on the horizontal plane.
    virtual void Move(const FInputActionValue& InputValue);

    // view direction, typically by modifying the camera's rotation.
    virtual void Look(const FInputActionValue& InputValue);

    // view direction, typically by modifying the camera's rotation.
    virtual void Sprint(const FInputActionValue& InputValue);

    // view direction, typically by modifying the camera's rotation.
    virtual void Crouch(const FInputActionValue& InputValue);

    // view direction, typically by modifying the camera's rotation.
    virtual void Slide(const FInputActionValue& InputValue);

};
