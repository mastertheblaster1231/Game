// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Game/Cust_DataTypes/Enumerations/ActionStates.h"
#include "GameCharacter.generated.h"

class AGenerator;
class UCrouchComponent;
class UClimbComponent;
class ABasePickupActor;
class UlineTraceComponent;
class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class APush;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class AGameCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/*Interact physical World Objects*/
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* InteractAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* DropObject;
	
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;
	
	/*Crouch Action*/
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* CrouchAction;
	
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* UseItemAction;;
	
	
public:
	AGameCharacter();

protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
	
#pragma region MovementValues
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float WalkSpeed    = 400.0f;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float SprintSpeed  = 350.0f;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float CrouchSpeed  = 150.0f;
	
#pragma endregion MovementValues
	
#pragma region component
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UlineTraceComponent> LineTraceComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UClimbComponent> ClimbingComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
		TObjectPtr<UCrouchComponent> CrouchingComponent; 
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	EActionStates ActionState;

#pragma endregion component
	
	
	UFUNCTION(BlueprintCallable) 
	void ShootTrace();
	
#pragma region ActorThings
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "fill,")
	TObjectPtr<ABasePickupActor> PickedupActor;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "fill")
	TObjectPtr<APush> PushableActor;
	
	UPROPERTY(EditAnywhere,meta = (AllowPrivateAccess = "true"), Category = "fill")
	TObjectPtr<AGenerator> GeneratorActor;

#pragma region ActorFunctions

	UFUNCTION()
	void StopAction();
	
	/*Intit  Coruch system*/
	UFUNCTION()
	void IntCrouch();
	
#pragma endregion ActorFunctions
	
#pragma endregion ActorThings
	
	UFUNCTION(BlueprintCallable)
	void DropItem();
	UFUNCTION(BlueprintCallable)
	void UsePickedItem();
	
	UFUNCTION(BlueprintCallable)
	void BeginPlay() override;

}; 

