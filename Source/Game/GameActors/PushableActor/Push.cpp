// Fill out your copyright notice in the Description page of Project Settings.


#include "Push.h"
#include "Components/BoxComponent.h"
#include "Player/Player Character/GameCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APush::APush()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("ObjectMesh");
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	BoxComponent->SetupAttachment(StaticMesh);
}

// Called when the game starts or when spawned
void APush::BeginPlay()
{
	Super::BeginPlay();
	
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &APush::OnOverlapBegin);
	BoxComponent->OnComponentEndOverlap.AddDynamic(this, &APush::OnOverlapEnd);
	
}

// Called every frame
void APush::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APush::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	
	//AGameCharacter* Player = Cast<AGameCharacter>(PlayerCharacter);
	if (!PlayerCharacter || PlayerCharacter->PushableActor) return;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, TEXT("Easy"));
	bisHolding = true;
	PlayerCharacter->PushableActor = this;
	
}


void APush::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TObjectPtr<AGameCharacter> Player = Cast<AGameCharacter>(OtherActor);
	
	bisPusable = true;
	if (!Player || !bisHolding) return;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, TEXT("OverlapBegin"));
	StaticMesh->SetSimulatePhysics(true);
}

void APush::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	TObjectPtr<AGameCharacter> Player = Cast<AGameCharacter>(OtherActor);
	if (!Player || bisHolding) return;
	
	
	bisPusable = false;
	bisHolding = false; //written extra
	StaticMesh->SetSimulatePhysics(false);
	
}

void APush::PushBox(FVector2D Vector)
{
	TObjectPtr<ACharacter> PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	TObjectPtr<AGameCharacter>PlayerC = Cast<AGameCharacter>(PlayerCharacter);
	
	if (!PlayerC ||!bisHolding) {this->StaticMesh->SetSimulatePhysics(false); return ;}
	
	FVector Forwardvector = PlayerC->GetActorForwardVector();
	FVector RightActor    = PlayerC->GetActorRightVector();
	FVector PushDirection = (Forwardvector* Vector.Y) + (RightActor * Vector.X); 
	PushDirection.Z = 0;
	
	PushDirection.Normalize();
	StaticMesh->SetSimulatePhysics(true);
	if (PushDirection.X > 0.2f)
	{
		StaticMesh->AddForce(PushDirection*BoxPushStrength*100);
	}else
	{
		StaticMesh->AddForce(PushDirection*BoxPushStrength*9000);
	}
}

void APush::StopPush(AGameCharacter* PlayerCharacter)
{
	TObjectPtr<AGameCharacter> Player = Cast<AGameCharacter>(PlayerCharacter);
	
	if (!Player ||!Player->PushableActor) return;
	bisHolding = false;
	bisPushing = false;
	StaticMesh->SetSimulatePhysics(false);
	Player->PushableActor = nullptr;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, TEXT("Endoooooo Action"));
	
}

