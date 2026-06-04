#include "QuestComponent.h"

UQuestComponent::UQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UQuestComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UQuestComponent::ActivateZombieHuntQuest()
{
	bIsQuestActive = true;
	CurrentKillCount = 0;
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("좀비 100마리 잡기 시작!"));
}

void UQuestComponent::AddZombieKillCount()
{
	if (!bIsQuestActive)
	{
		return;
	}

	CurrentKillCount++;
	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, FString::Printf(TEXT("퀘스트 진행사항: %d / %d"), CurrentKillCount, TargetKillCount));

	if (CurrentKillCount >= TargetKillCount)
	{
		bIsQuestActive = false;
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("퀘스트 완료!"));

		// 퀘스트 보상
	}
}

bool UQuestComponent::IsQuestActive() const
{ 
	return bIsQuestActive; 
}

int32 UQuestComponent::GetCurrentKillCount() const
{ 
	return CurrentKillCount; 
}

int32 UQuestComponent::GetTargetKillCount() const
{ 
	return TargetKillCount; 
}