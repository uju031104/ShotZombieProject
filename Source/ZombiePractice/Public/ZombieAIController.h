#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ZombieAIController.generated.h"

class AZombie;

namespace BBKeys
{
	const FName DistanceToPlayer = TEXT("DistanceToPlayer");
	const FName bIsInSight = TEXT("bIsInSight");
	const FName TargetActor = TEXT("TargetActor");
	const FName CurrentHP = TEXT("CurrentHP");
}

UCLASS()
class ZOMBIEPRACTICE_API AZombieAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	AZombieAIController();

	// 몽타주 시간을 저장할 변수
	float MontageTime;
	// BT 에셋 변수(블루프린트에서 설정)
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBehaviorTree> BTAsset;

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;
	bool IsCanAttackSight();

private:
	// 공격중인지 판단하는 변수
	bool bIsAttaking;
	FTimerHandle AttackTimer;
	UPROPERTY()
	TObjectPtr<ACharacter> PlayerCharacter;
	UPROPERTY()
	TObjectPtr<AZombie> Zombie;
};
