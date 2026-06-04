// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "ZombiePracticeCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UQuestComponent;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AZombiePracticeCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ShotAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AimAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InterAction;

public:
	AZombiePracticeCharacter();
	
	// 현재 체력을 가져오는 함수
	UFUNCTION(BlueprintPure, Category = "Health")
	int32 GetHealth() const;
	// OverheadHP를 갱신하는 함수
	UFUNCTION()
	void UpdateOverheadHP();
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> DeathMontage;

	virtual void BeginPlay() override;
protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	void Shot(const FInputActionValue& Value);

	void StartAiming();
	void StopAiming();

	// 스폰할 총 클래스 (블루프린트에서 선택 가능하도록)
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<class ATemplateWeapon_Shotgun> WeaponClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class UWidgetComponent> OverheadWidget;

	// 현재 장착된 총 저장용
	UPROPERTY()
	class ATemplateWeapon_Shotgun* CurrentWeapon;

	// 사망 처리 함수 (체력이 0 이하가 되었을 때 호출)
	UFUNCTION(BlueprintCallable, Category = "Health")
	virtual void OnDeath(AController* InInstigator);
	UFUNCTION(BlueprintCallable, Category = "Health")
	void OnDamaged(float NewHealth, float MaxHealth, float HealthChange);
	

protected:

	virtual void NotifyControllerChanged() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

private:
	// 에임 상태
	bool bIsAiming = false;

	// 설정값, 블루프린트에서도 가능
	UPROPERTY(EditAnywhere, Category = "Aim")
	float NormalArmLength = 300.f;
	UPROPERTY(EditAnywhere, Category = "Aim")
	float AimArmLength = 150.f;
	UPROPERTY(EditAnywhere, Category = "Aim")
	float NormalFOV = 90.f;
	UPROPERTY(EditAnywhere, Category = "Aim")
	float AimFOV = 70.f; // 숫자가 작을수록 줌인(Zoom-in) 효과
	UPROPERTY(EditAnywhere, Category = "Aim")
	FVector NormalSocketOffset = FVector(0.f, 0.f, 0.f);
	UPROPERTY(EditAnywhere, Category = "Aim")
	FVector AimSocketOffset = FVector(0.f, 50.f, 40.f); // 어깨 너머 뷰
	// 총기 반동을 위한 클래스 타입
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<UCameraShakeBase> FireShakeClass;

	virtual void Tick(float DeltaTime) override;


protected:
	// 상호작용 키(E)를 눌렀을 때 실행될 함수
	void OnInteract();

	// UI Widget
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> QuestWidgetClass;

private:
	// 현재 플레이어가 겹쳐(Overlap) 있는 큐브 액터를 기억할 포인터
	// 아무것도 안 겹쳐있을 때는 nullptr
	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<AActor> CurrentInteractableActor;

	// 좀비 잡기 Quest
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UQuestComponent> QuestComponent;

public:
	// 큐브가 플레이어에게 상호작용 가능한 범위 내인지 아닌지 알려주는 함수
	void SetCurrentInteractableActor(AActor* InActor);

	// 컴포넌트에 접근할 수 있게 열어주는 Getter 함수
	UQuestComponent* GetQuestComponent() const;
};

