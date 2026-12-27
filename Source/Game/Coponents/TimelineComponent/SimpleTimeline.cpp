// Fill out your copyright notice in the Description page of Project Settings.


#include "SimpleTimeline.h"
#include "Components/TimelineComponent.h"


// Sets default values for this component's properties
USimpleTimeline::USimpleTimeline()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USimpleTimeline::BeginPlay()
{
	Super::BeginPlay();
	
	Timeline = NewObject<UTimelineComponent>( GetOwner());
	Timeline->RegisterComponent();
	
	
	if (! TimelineCurve) return;
	FOnTimelineFloat TimelineFunction;
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f, FColor::Green, TEXT("REACHED HEIGHT"));
	
	TimelineFunction.BindUFunction(this ,  FName("UpdateTimeline"));
	Timeline->AddInterpFloat(TimelineCurve , TimelineFunction);

	// ...
	
}


// Called every frame
void USimpleTimeline::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void USimpleTimeline::UpdateTimeline(float Value)
{
	if (!Timeline) return;
	if (!GetOwner()) return;
	FVector Destination = FMath::Lerp (Source, Target,  Value);
	
	
	GetOwner()->SetActorLocation(Destination);
	
}

void USimpleTimeline::StartTimeline(FVector InSource, FVector InTarget)
{
	if (!GetOwner() || !Timeline) return;
	Source = InSource;
	Target = InTarget;
	
	Timeline->Play();
}

void USimpleTimeline::ReverseTimeline()
{
	if (!Timeline) return;
	Timeline->Reverse();
}

