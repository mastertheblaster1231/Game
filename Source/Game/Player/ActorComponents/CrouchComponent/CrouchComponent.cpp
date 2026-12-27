// Fill out your copyright notice in the Description page of Project Settings.


#include "CrouchComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values for this component's properties
UCrouchComponent::UCrouchComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}

// Called when the game starts
void UCrouchComponent::BeginPlay()
{
	Super::BeginPlay();
	
	Character = Cast<ACharacter>(GetOwner());
	if (!Character) return;
	UCharacterMovementComponent* CharacterMovement = Character->GetCharacterMovement();
	if (!CharacterMovement)  return;
	CharacterMovement->NavAgentProps.bCanCrouch = true;
	CharacterMovement->MaxWalkSpeedCrouched = CrouchSpeed;
	CharacterMovement->SetCrouchedHalfHeight(CrouchHalfHeight);
	
	CameraTimeline = NewObject<UTimelineComponent>( this, TEXT("CameraTimeline") );
	CameraTimeline->RegisterComponent();
	
	if (AGameCharacter* PlayerCharacter = Cast<AGameCharacter>(Character))
	{
		if (UCameraComponent* Cam = PlayerCharacter->GetFirstPersonCameraComponent())
		{
			CamZlocation = Cam->GetRelativeLocation().Z;
		}
	}
	if (!CameraSpeedCurve) return;

	FOnTimelineFloat CameraHandle;
	CameraHandle.BindUFunction(this, TEXT("CamMoveDown"));
	CameraTimeline->AddInterpFloat(CameraSpeedCurve, CameraHandle);
	CameraTimeline->SetLooping(false);
	// ...
}


// Called every frame
void UCrouchComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// ...
}

void UCrouchComponent::CrouchCamera()
{
	
}

void UCrouchComponent::CamMoveDown(float Value)
{
	if (!Character) return;
	AGameCharacter* PlayerCharacter = Cast<AGameCharacter>(Character);
	if (PlayerCharacter && PlayerCharacter->GetFirstPersonCameraComponent())
	{
		UCameraComponent* CameraComponent = PlayerCharacter->GetFirstPersonCameraComponent();
		if (!CameraComponent) return;
		
		FVector CamZvector = CameraComponent->GetRelativeLocation();
		
		/*lerping Camera*/
		float MoveCamera =  FMath::Lerp (CamZlocation,CamZCrouchLocation , Value);
		CameraComponent->SetRelativeLocation(FVector( CamZvector.X, CamZvector.Y,MoveCamera));
	}
}	

void UCrouchComponent::StartCrouch()
{
	if (!Character)  return;
	AGameCharacter* PlayerCharacter = Cast<AGameCharacter>(Character);
	PlayerCharacter->ActionState = EActionStates::Crouch;
	Character->Crouch();
	CameraTimeline->Play();
}

void UCrouchComponent::StopCrouch()
{
	if (!Character)  return;
	AGameCharacter* PlayerCharacter = Cast<AGameCharacter>(Character);
	PlayerCharacter->ActionState = EActionStates::Walk;
	Character->UnCrouch();
	CameraTimeline->Reverse();
}

void UCrouchComponent::ToggleCrouch()
{
	if (!Character)  return;
	
	/*Toogle Action*/
	if (IsCrouching())
	{
		StopCrouch();
	}else
	{
		StartCrouch();
	}
}

bool UCrouchComponent::IsCrouching()
{
	return Character != nullptr && Character->bIsCrouched;
}

