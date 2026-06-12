#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Subsystems/SubsystemCollection.h"
#include "PooledObjectData.h"
#include "MyWorldSubsystem.generated.h"

class UPooledObject;

USTRUCT(BlueprintType)
struct FSingleObjectPool
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<UPooledObject*> PooledObjects;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPoolerCleanup);

UCLASS()
class ZOMBIEPRACTICE_API UMyWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// 서브시스템 라이프사이클
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// 핵심 기능
	UFUNCTION(BlueprintCallable)
	AActor* GetPooledActor(FString Name);
	UFUNCTION(BlueprintCallable)
	void RecycleActor(AActor* PooledActor);
	UFUNCTION(BlueprintCallable)
	void RecyclePooledObject(UPooledObject* PoolCompRef);
	UFUNCTION(BlueprintCallable)
	void Broadcast_PoolerCleanup();

	UPROPERTY()
	FOnPoolerCleanup OnPoolerCleanup;

	// 데이터 설정 (데이터 테이블이나 외부 설정을 통해 초기화 권장)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPooledObjectData> PooledObjectData;

private:
	void RegenItem(int32 PoolIndex, int32 PositionIndex);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FSingleObjectPool> Pools;

};
