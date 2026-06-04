#include "QuestWindowWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "ZombiePracticeCharacter.h"
#include "QuestComponent.h"

void UQuestWindowWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (AcceptButton)
	{
		AcceptButton->OnClicked.AddDynamic(this, &UQuestWindowWidget::OnAcceptClicked);
	}

	if (CancelButton)
	{
		CancelButton->OnClicked.AddDynamic(this, &UQuestWindowWidget::OnCancelClicked);
	}
}

void UQuestWindowWidget::OnAcceptClicked()
{
	// 위젯을 열어준 주체인 플레이어 캐릭터 가져옴 GetOwningPlayerPawn()
	AZombiePracticeCharacter* Player = Cast<AZombiePracticeCharacter>(GetOwningPlayerPawn());
	if (Player)
	{
		UQuestComponent* QuestComp = Player->GetQuestComponent();
		if (QuestComp)
		{
			QuestComp->ActivateZombieHuntQuest();
		}
	}

	CloseWidget();
}

void UQuestWindowWidget::OnCancelClicked()
{
	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Quest Canceled."));
	
	CloseWidget();
}

void UQuestWindowWidget::CloseWidget()
{
	APlayerController* PC = GetOwningPlayer();
	if (PC)
	{
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;
	}

	// 화면에서 UI 지우기
	RemoveFromParent();
}