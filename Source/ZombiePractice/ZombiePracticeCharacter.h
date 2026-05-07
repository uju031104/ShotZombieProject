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

public:
	AZombiePracticeCharacter();
	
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

	// 현재 장착된 총 저장용
	UPROPERTY()
	class ATemplateWeapon_Shotgun* CurrentWeapon;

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
};

