#pragma once
#include "CoreMinimal.h"
#include "ActorStruct.generated.h"

USTRUCT(BlueprintType)
struct FActorData
{

	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> ItemClass = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Icon = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ActorName =NAME_None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bisObjectPicked = false;

	
};