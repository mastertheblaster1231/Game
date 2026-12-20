#pragma once
#include "CoreMinimal.h"
#include "ActorStruct.generated.h"

USTRUCT(BlueprintType)
struct FActorData
{

	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ActorName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bisObjectPicked;
	
};