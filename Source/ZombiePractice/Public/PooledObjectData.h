#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "PooledObjectData.generated.h"

USTRUCT(BlueprintType)
struct FPooledObjectData : public FTableRowBase
{
	GENERATED_BODY()

	FPooledObjectData()
	{
		ActorTemplate = nullptr;
		PoolSize = 1;
		bCanGrow = false;
		ActorName = "Default";
	}

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> ActorTemplate;

	UPROPERTY(EditAnywhere)
	int32 PoolSize;

	// 부족한 만큼 더 만드는 기능을 수락할지 안할지
	UPROPERTY(EditAnywhere)
	bool bCanGrow;

	UPROPERTY(EditAnywhere)
	FString ActorName;
};