#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Zombie.generated.h"

class UAnimMontage;
class UZombieAttackComponent;

UCLASS()
class ZOMBIEPRACTICE_API AZombie : public ACharacter
{
	GENERATED_BODY()

public:
	AZombie();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ZombieAttack")
	TObjectPtr<UZombieAttackComponent> ZombieAttackComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> AttackMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> DeathMontage;
	float CurrentHP = 100.f;

	UFUNCTION()
	void OnDeath(AController* InInstigator);

protected:

	virtual void BeginPlay() override;
};
