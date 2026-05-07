#include "BTTask_Attack.h"
#include "ZombieAIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Zombie.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = TEXT("Attack Player");
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AZombieAIController* ZombieAIController = Cast<AZombieAIController>(OwnerComp.GetAIOwner());
	AZombie* Zombie = Cast<AZombie>(ZombieAIController->GetPawn());
	if (!ZombieAIController || !Zombie)
	{
		return EBTNodeResult::Failed;
	}

	ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (PlayerCharacter)
	{	
		ZombieAIController->SetFocus(PlayerCharacter);
		
		// ¸ùÅ¸ÁÖ Àç»ý
		UAnimInstance* AnimInstance = Zombie->GetMesh()->GetAnimInstance();
		if (AnimInstance && Zombie->AttackMontage.Num() > 0)
		{
			int32 RandomIndex = FMath::RandRange(0, Zombie->AttackMontage.Num() - 1);
			ZombieAIController->MontageTime = AnimInstance->Montage_Play(Zombie->AttackMontage[RandomIndex]);
			ZombieAIController->StopMovement();
		}

		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

