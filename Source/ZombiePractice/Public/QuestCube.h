#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "QuestCube.generated.h"

// 컴포넌트 전방 선언
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class ZOMBIEPRACTICE_API AQuestCube : public AActor
{
	GENERATED_BODY()

public:
	AQuestCube();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* CubeMesh;

	// 플레이어가 충돌 범위에 들어왔을 때/나갔을 때 실행될 언리얼 함수들
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};