// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "QuestWindowWidget.generated.h"

class UButton;

UCLASS()
class ZOMBIEPRACTICE_API UQuestWindowWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	// 위젯이 생성되고 초기화될 때 실행되는 함수
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* AcceptButton;

	UPROPERTY(meta = (BindWidget))
	UButton* CancelButton;

	UFUNCTION()
	void OnAcceptClicked();

	UFUNCTION()
	void OnCancelClicked();

private:
	void CloseWidget();
};
