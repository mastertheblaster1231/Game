// Fill out your copyright notice in the Description page of Project Settings.


#include "Generator.h"

#include "Components/BoxComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/Character.h"


// Sets default values
AGenerator::AGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	GeneratorMesh           = CreateDefaultSubobject<UStaticMeshComponent>("GeneratorMesh");
	GeneratorHandle        = CreateDefaultSubobject<UStaticMeshComponent>("GeneratorHandle");
	GeneratorOverlapBox= CreateDefaultSubobject<UBoxComponent>("GeneratorOverlap");
	LightIndicator            = CreateDefaultSubobject<UPointLightComponent>("LightIndicator");
	
	GeneratorHandle            ->SetupAttachment(GeneratorMesh);
	GeneratorOverlapBox    ->SetupAttachment(GeneratorMesh);
	LightIndicator                ->SetupAttachment(GeneratorMesh);
}

/*On generator Code*/
void AGenerator::OnGenerator()
{
	if (!bCanInteractGenerator) return;
	
	LightIndicator->SetLightColor(FColor::Green); 
	
	StartDrain();  /*Start Consuming Power*/
}

/*Off generator Code*/
void AGenerator::OffGenerator()
{
	if (!bCanInteractGenerator) return;
	
	LightIndicator->SetLightColor(FColor::Red);
	PauseDrain(); /*Pause Consuming Power*/
}

void AGenerator::StartDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	/*Subtracts  it from AvaliableGenerator power every IncomingPowerConsumption seconds*/
	World->GetTimerManager().SetTimer(TimerHandle , [this]()
	{
		if (AvaliableGeneratorPower <= 0.0f) { PauseDrain();  return;}
		/*Helps to stop at exactly 0,0f ,  and don't allow values like -1,-2*/
		AvaliableGeneratorPower = FMath::Max(0.0f , AvaliableGeneratorPower - IncomingPowerConsumption);
	} , 
	DrainInterval , true);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerStarted"));
}

// Stop cancels and clears the timer;
void AGenerator::StopDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().ClearTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerStopped"));
}

// Pause (freezes the 5s countdown where it is)
void AGenerator::PauseDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().PauseTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerPaused"));
}

// Unpause (resumes from the remaining time)
void AGenerator::ResumeDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().UnPauseTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerUnpaused"));
}

// Called when the game starts or when spawned
void AGenerator::BeginPlay()
{
	Super::BeginPlay();
	GeneratorOverlapBox->OnComponentBeginOverlap.AddDynamic(this ,  &AGenerator::OnOverlapBegin);
	GeneratorOverlapBox->OnComponentEndOverlap.AddDynamic(this ,  &AGenerator::OnOverlapEnd);
}

void AGenerator::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character) return;
	bCanInteractGenerator = true;
}

void AGenerator::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character) return;
	bCanInteractGenerator = false;
}

void AGenerator::SendOnSwitches_Implementation(ASwitch* Switch ,float TotalPowerConsumption)
{
	IElectricityInterface::SendOnSwitches_Implementation(Switch, TotalPowerConsumption);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("Recieved Data to Generator"));
}

void AGenerator::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	
	if (bisGeneratorOn)
	{
		/*OFF Generator*/
		OffGenerator(); 
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Generator Off"));
	}else
	{
		if (AvaliableGeneratorPower <= 0.0f) return; /* return if there is no Power*/
		/*On Generator*/
		OnGenerator();
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Generator ON"));
	}
	bisGeneratorOn = !bisGeneratorOn;
}

// Called every frame
void AGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

