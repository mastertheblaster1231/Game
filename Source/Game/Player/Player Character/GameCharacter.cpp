// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game.h"
#include "Player/PlayerContorller/GamePlayerController.h"
#include "GameInterfaces/InteractiveInterfaces/Interact.h"
#include "Game/GameActors/PickupBaseClass/BasePickupActor.h"
#include "GameActors/PushableActor/Push.h"
#include "Game/Player/ActorComponents/CrouchComponent/CrouchComponent.h"
#include "Game/Player/ActorComponents/ClimbingComponent/ClimbComponent.h"
#include "Game/Player/ActorComponents/LineTraceComponent/lineTraceComponent.h"
#include "GameActors/Electricity Components/Generator/Generator.h"
#include "Kismet/GameplayStatics.h"

AGameCharacter::AGameCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("Head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;
	

	// configure the character comp
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
	
	/*Action Components*/
	LineTraceComponent = CreateDefaultSubobject<UlineTraceComponent>(TEXT("Line TraceComponent"));
	ClimbingComponent    = CreateDefaultSubobject<UClimbComponent>(TEXT("ClimbingComponent"));
	CrouchingComponent  =  CreateDefaultSubobject<UCrouchComponent>(TEXT("CrouchingComponent"));  
	
}

void AGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started,  this, &AGameCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed,this, &AGameCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered,this, &AGameCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered,this, &AGameCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered,this, &AGameCharacter::LookInput);
		
		//Interact Line Trace
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started,this, &AGameCharacter::ShootTrace);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &AGameCharacter::StopAction);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Canceled, this, &AGameCharacter::StopAction);
		
		//Drop Item
		EnhancedInputComponent->BindAction(DropObject, ETriggerEvent::Started,this, &AGameCharacter::DropItem);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &AGameCharacter::IntCrouch);
		
		//Use item
		EnhancedInputComponent->BindAction(UseItemAction , ETriggerEvent::Started, this, &AGameCharacter::UsePickedItem);
		
	}
	else
	{
		UE_LOG(LogGame, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AGameCharacter::ShootTrace()
{
	LineTraceComponent = FindComponentByClass<UlineTraceComponent>();
	if (!LineTraceComponent) return;
	
	AGamePlayerController* PC = Cast<AGamePlayerController>(GetController());
	if (!PC || !PC->PlayerCameraManager) return;
	
	FVector Start           = PC->PlayerCameraManager->GetCameraLocation();
	FRotator CameraRotation = PC->PlayerCameraManager->GetCameraRotation();
	FVector End             = Start + ( CameraRotation.Vector() * 1000.0f );  //forward Vector
	FHitResult HitResult;
	
	bool bHit = LineTraceComponent->SphereTraceComponent(GetWorld(), Start, End, HitResult); //Calls linetraceComponent Function
	if (!bHit) return;
	
	AActor* HitActor = HitResult.GetActor();
	if (!HitActor) return;
	if (!HitActor->GetClass()->ImplementsInterface(UInteract::StaticClass())) return;
	IInteract::Execute_Interact(HitActor, this); /*Calling Intearact Interface with Player Details*/
	
}


void AGameCharacter::StopAction()
{
	/*Stop Push Action*/
	if (!PushableActor) return;
	PushableActor->StopPush(this);
}

void AGameCharacter::IntCrouch()
{
	if (!CrouchingComponent) return;
	CrouchingComponent->ToggleCrouch();
	
}

/*Drop PickUp Object*/
void AGameCharacter::DropItem()
{
	if (!PickedupActor) return;
	PickedupActor->DropPickup_Implementation(this);
	
}

void AGameCharacter::UsePickedItem()
{
	if (!PickedupActor) return;
	
	ABasePickupActor* pickedActor = Cast<ABasePickupActor>(PickedupActor);
	if (!pickedActor) return;
	if (!pickedActor->GetClass()->ImplementsInterface(UInteract::StaticClass())) return;
	IInteract::Execute_UseItem(pickedActor , this); 
	
	
}

void AGameCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	AActor* Generatoractor= UGameplayStatics::GetActorOfClass(GetWorld() , AGenerator::StaticClass());
	GeneratorActor = Cast<AGenerator>(Generatoractor);
	
}


void AGameCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();
	
	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);
	
	/*Pushable Actor */
	if (!PushableActor || !PushableActor->bisPusable)  return;
	
	if (!PushableActor->bisHolding) return;
	//PushableActor->CharacterMovementVector = Value.Get<FVector2D>(); z	
	PushableActor->PushBox(Value.Get<FVector2D>());
}


void AGameCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AGameCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AGameCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		/*Ladder Climbing mechanism*/
		if (ClimbingComponent->isClimbing()) 
		{
			ClimbingComponent->Climbvertically(Forward);
			return;
		}
		
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AGameCharacter::DoJumpStart()
{
	if (ClimbingComponent && ClimbingComponent->LadderActor
		                   && ClimbingComponent->LadderActor->bCanClimb)
	{
		ClimbingComponent->StopClimbing();
		return;
	}
	// pass Jump to the character
	Jump();
}

void AGameCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}


