#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "QuestComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ZOMBIEPRACTICE_API UQuestComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UQuestComponent();

protected:
	virtual void BeginPlay() override;

public:

	void ActivateZombieHuntQuest();

	void AddZombieKillCount();

	// 퀘스트 상태 확인
	bool IsQuestActive() const;
	int32 GetCurrentKillCount() const;
	int32 GetTargetKillCount() const;

private:
	UPROPERTY(VisibleAnywhere, Category = "Quest")
	bool bIsQuestActive = false;

	UPROPERTY(VisibleAnywhere, Category = "Quest")
	int32 CurrentKillCount = 0;

	UPROPERTY(EditAnywhere, Category = "Quest")
	int32 TargetKillCount = 100; // 목표치

};