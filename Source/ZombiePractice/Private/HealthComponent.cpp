#include "HealthComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "ZombiePracticeCharacter.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	// GetOwner()->OnTakeAnyDamage, OnTakePointDamage,.. 얘네가 TakeDamage의 델리게이트
	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::DamageTake);

}

void UHealthComponent::DamageTake(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* Instigator, AActor* Causer)
{
	float FinalDamage = FMath::Min(Damage, CurrentHealth); // 0이하로 안빠지게 최종 데미지(오버킬 차단)
	CurrentHealth -= FinalDamage;

	OnHealthDamaged.Broadcast(CurrentHealth, MaxHealth, FinalDamage);
	if (CurrentHealth <= 0.f)
	{
		OnHealthDead.Broadcast(Instigator);
	}

	AActor* Owner = GetOwner();
	if (Owner)
	{
		AZombiePracticeCharacter* ZombiePracticeCharacter = Cast<AZombiePracticeCharacter>(Owner);
		if (ZombiePracticeCharacter)
		{
			ZombiePracticeCharacter->UpdateOverheadHP();
		}
	}
}


void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//MaxHealth = 100.f;
	//GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Green, FString::Printf(TEXT("HP: %f"), CurrentHealth));
}

