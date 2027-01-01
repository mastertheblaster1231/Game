// Fill out your copyright notice in the Description page of Project Settings.


#include "Fuel.h"

#include "GameActors/Electricity Components/Generator/Generator.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values
AFuel::AFuel()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AFuel::BeginPlay()
{
	Super::BeginPlay();
	
	
	
}

void AFuel::UseItem_Implementation(AGameCharacter* PlayerCharacter)
{
	Super::UseItem_Implementation(PlayerCharacter);
	
	AGameCharacter* player = Cast<AGameCharacter>(PlayerCharacter);
	if (!player) return;
	GEngine->AddOnScreenDebugMessage(42, 2.0f, FColor::Green, "KINDAAAAAAAAAAAAAAA");
	if (!player->GeneratorActor) return;
	GEngine->AddOnScreenDebugMessage(42, 2.0f, FColor::Green, "KINDAAAAAAAAAAAAAAA2222");
	AGenerator* generator = player->GeneratorActor;
	if (FuelQuantity <=0 ) return;  /*Destroy if required*/
	
	float FillQuantity =  generator->TotalGeneratorPower -  generator->AvaliableGeneratorPower;	
	
	if (FillQuantity >FuelQuantity)  // eg : 50 > 20
	{
		generator->AvaliableGeneratorPower += FuelQuantity;
		
		UE_LOG(LogTemp, Log, TEXT("FuelQuantity remaining: %.1f"), generator->AvaliableGeneratorPower);
		FuelQuantity = 0;
	}else
	{
		FuelQuantity = FMath::Max(0.f, FuelQuantity - FillQuantity);
		generator->AvaliableGeneratorPower += FuelQuantity;
		UE_LOG(LogTemp, Log, TEXT("FuelQuantity remaining: %.1f"), FuelQuantity);
		GEngine->AddOnScreenDebugMessage(42, 2.0f, FColor::Green, "KINDAAAAAAAAAAAAAAA3333");
	}
	player->GeneratorActor->RefuelGenerator(FuelQuantity);
}

// Called every frame
void AFuel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

