// Fill out your copyright notice in the Description page of Project Settings.


#include "ClimbComponent.h"

#include "Components/CapsuleComponent.h"
#include "Game/GameActors/Ladder/Ladder.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/TimelineComponent.h"
#include "Coponents/TimelineComponent/SimpleTimeline.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values for this component's properties
UClimbComponent::UClimbComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	// ...
}


// Called when the game starts
void UClimbComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (!AlignCurve ||!GetOwner()) return;
	FOnTimelineFloat TimeLineHandle;
	 
	LadderTimeline = NewObject<UTimelineComponent>(this, TEXT("LadderTimeLine"));
	LadderTimeline->RegisterComponent();
	
	Timeline = NewObject<USimpleTimeline>(this, TEXT("Timeline"));
	Timeline->TimelineCurve = AlignCurve;
	Timeline->RegisterComponent();
	
	
	TimeLineHandle.BindUFunction( this, "SmoothAlign");
	LadderTimeline->AddInterpFloat(AlignCurve, TimeLineHandle);
	LadderTimeline->SetLooping(false);
	
	// ..
}


// Called every frame
void UClimbComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UClimbComponent::isClimbing()
{
	if (!LadderActor) return false;
	return LadderActor->bCanClimb;
}

void UClimbComponent::StartClimbing()
{
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character || !LadderActor) return;
	
	
	LadderActor->bisClimbing = true;
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	/*Character->GetCharacterMovement()->bOrientRotationToMovement = false; */
	Character->GetCharacterMovement()->StopMovementImmediately();
	Character->GetCharacterMovement()->BrakingDecelerationFlying = 10000.0f;
	
	AGameCharacter* PlayerCharacter =  Cast<AGameCharacter>(Character);
	if (!PlayerCharacter) return;
	PlayerCharacter->ActionState = EActionStates::Climb;
}

/*Ticks while Climbing*/
void UClimbComponent::Climbvertically(float ClimbSpeed)
{
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character) return;
	if (!LadderActor) return;
	if ( CheckClimbHeight( LadderActor->GetActorScale3D().Z*100) ) return ;
	//LadderActor->bisClimbing = true;
	if (FMath::Abs(ClimbSpeed) >0.1f)
	{
		Character->AddMovementInput(FVector::UpVector, ClimbSpeed*0.07);
		Character->GetCharacterMovement()->Velocity.X  = 0.0f;
		Character->GetCharacterMovement()->Velocity.Y  = 0.0f;
	} 
}

void UClimbComponent::StopClimbing()
{
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character || !LadderActor) return;
	
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	/*Character->GetCharacterMovement()->bOrientRotationToMovement = true;*/
	Character->GetCharacterMovement()->BrakingDecelerationFlying = 0.0f;
	LadderActor->bisClimbing = false;
	LadderActor = nullptr;
	
	AGameCharacter* PlayerCharacter =  Cast<AGameCharacter>(Character);
	if (!PlayerCharacter) return;
	PlayerCharacter->ActionState = EActionStates::Walk;
	
}

	void UClimbComponent::AlignCharacter(FVector TargetLocation)
	{
		if (!LadderActor) return;
		ACharacter* Character = Cast<ACharacter>(GetOwner());
		if (!Character) return;
		
		 PlayerLocation = Character->GetActorLocation();
		 AlignLocation = TargetLocation; 
	
	LadderTimeline->Play();
	
	}


void UClimbComponent::SmoothAlign(float Value)
{	
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	
	FVector MoveLocation  = FMath::Lerp(PlayerLocation, AlignLocation, Value);
	Character->SetActorLocation(MoveLocation);

}

bool UClimbComponent::CheckClimbHeight(float ZLength)
{
	
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character) return false;
	FVector CharLocation = Character->GetActorLocation();
	float CharZLocation= CharLocation.Z;
	
	if (CharZLocation > ZLength)
	{    /*Checking  The character did Character reched the end of the ladder*/
		if (!Timeline || !LadderActor) return false;
		
		FVector Destination = LadderActor->FinalDestinationCapsule->GetComponentLocation();
		LadderActor->SetActorEnableCollision(false);
		Timeline->StartTimeline(CharLocation ,Destination );
		StopClimbing();
		return true;
	}
	return false;
}

void UClimbComponent::MoveFinalDestination(FVector CharLcoation)
{
	if (!LadderActor) return;
	
}


