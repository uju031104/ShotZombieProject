#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class ZOMBIEPRACTICE_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponBase();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UArrowComponent> FirePoint;
	UFUNCTION(BlueprintCallable)
	virtual void Fire();

	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 AmmoPerFire;
	//남은 탄약수
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 CurrentAmmo;
	//탄약 보유량
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxAmmo;
	//연사속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RoF;
	//유효사거리
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Range;
	//데미지양
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamagePerHit;
	//쏠수있나
	UPROPERTY(BlueprintReadWrite)
	bool CanFire;
	//연사속도 제어를 위한 핸들
	UPROPERTY(BlueprintReadWrite)
	FTimerHandle TimerFireDelay;

	UFUNCTION()
	void HandleFireDelay();

	virtual void BeginPlay() override;
};
