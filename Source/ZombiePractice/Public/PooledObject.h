#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ZOMBIEPRACTICE_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:
	void Init(class UMyWorldSubsystem* Owner);

	// ÀÚ¸ê ¹öÆ°
	UFUNCTION(BlueprintCallable)
	void RecycleSelf();

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	bool bIsPoolActive;

private:
	TObjectPtr<class UMyWorldSubsystem> ObjectPool;

	// ÀÚ¸ê¹öÆ°
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
};
