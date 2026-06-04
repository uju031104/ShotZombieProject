#include "Zombie.h"
#include "ZombieAIController.h"
#include "ZombieAttackComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionComponent.h" 
#include "Perception/AISenseConfig_Sight.h"    
#include "ZombiePracticeCharacter.h"
#include "HealthComponent.h"
#include "QuestComponent.h"

AZombie::AZombie()
{
	PrimaryActorTick.bCanEverTick = false;

	ZombieAttackComponent = CreateDefaultSubobject<UZombieAttackComponent>(TEXT("ZombieAttackComponent"));

	GetMesh()->AddRelativeLocation(FVector(0.f, 0.f, -90.f));
	GetMesh()->AddRelativeRotation(FRotator(0.f, -90.f, 0.f));
	
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	if (MoveComp)
	{
		MoveComp->MaxWalkSpeed = 50.f;

		// 회전 속도 (Yaw) 조절 - 뚝뚝 끊기는 현상 방지
		MoveComp->RotationRate = FRotator(0.0f, 180.0f, 0.0f); // 수치가 낮을수록 회전이 부드러워짐
		// 이동 방향으로 자동 회전 설정
		MoveComp->bOrientRotationToMovement = true;
		// 컨트롤러 회전 사용 안 함 (캐릭터가 휙 돌아가는 것 방지)
		bUseControllerRotationYaw = false;
		// 군중 회피(RVO Avoidance) 활성화 - 좀비끼리 겹치는 현상 방지
		MoveComp->bUseRVOAvoidance = true;
		MoveComp->AvoidanceWeight = 0.3f;
	}
}

// Called when the game starts or when spawned
void AZombie::BeginPlay()
{
	Super::BeginPlay();
	
	UHealthComponent* HealthComponent = GetComponentByClass<UHealthComponent>();
	if (!HealthComponent)
	{
		return;
	}
	HealthComponent->OnHealthDead.AddDynamic(this, &AZombie::OnDeath);
}

// Called every frame
void AZombie::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AZombie::OnDeath(AController* InInstigator)
{
	if (!InInstigator)
	{
		return;
	}

	// 좀비 죽었을 때 킬 카운트 증가
	AZombiePracticeCharacter* KillerPlayer = Cast<AZombiePracticeCharacter>(InInstigator->GetPawn());
	if (KillerPlayer)
	{
		UQuestComponent* QuestComp = KillerPlayer->GetQuestComponent();
		if (QuestComp)
		{
			QuestComp->AddZombieKillCount();
		}
	}

	AZombieAIController* ZombieAIController = Cast<AZombieAIController>(GetController());
	AZombie* Zombie = Cast<AZombie>(ZombieAIController->GetPawn());
	if (!ZombieAIController || !Zombie)
	{
		UE_LOG(LogTemp, Warning, TEXT("No Zombie, AI"));
		return;
	}

	UAnimInstance* AnimInstance = Zombie->GetMesh()->GetAnimInstance();
	if (AnimInstance && Zombie->DeathMontage.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, Zombie->DeathMontage.Num() - 1);
		AnimInstance->Montage_Play(Zombie->DeathMontage[RandomIndex]);
	}

	ZombieAIController->StopMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
	SetLifeSpan(3.0f);
}



