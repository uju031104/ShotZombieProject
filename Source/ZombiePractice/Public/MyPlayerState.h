#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"

UCLASS()
class ZOMBIEPRACTICE_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AMyPlayerState();

	void SetPartyID(int32 NewPartyID);
	int32 GetPartyID() const;

private:
	// 기본값은 -1
	UPROPERTY(VisibleAnywhere, Category = "Party")
	int32 PartyID = -1;
};
