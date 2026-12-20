// Fill out your copyright notice in the Description page of Project Settings.


#include "lineTraceComponent.h"

#include "Kismet/KismetSystemLibrary.h"

bool UlineTraceComponent::SphereTraceComponent(const UObject* WorldContextObject, 
	const FVector Start,
	const FVector End,
	FHitResult& OutHit)
{
	
	if (Start == FVector::ZeroVector || End == FVector::ZeroVector) 
		return false;       
	
	TArray<TObjectPtr<AActor>> ActorsToIgnore;
	ActorsToIgnore.Add(GetOwner());
	UKismetSystemLibrary::SphereTraceSingle(GetWorld(), 
		Start,
		End,
		10.0f,
		ETraceTypeQuery::TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		OutHit,
		false
		);
	
	return true;
}
