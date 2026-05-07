#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Zombie.generated.h"

class UAnimMontage;

UCLASS()
class ZOMBIEPRACTICE_API AZombie : public ACharacter
{
	GENERATED_BODY()

public:
	AZombie();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> AttackMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> DeathMontage;
	float CurrentHP = 100.f;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	void OnDeath();
protected:
	float MaxHP = 100.f;

	virtual void BeginPlay() override;
};
