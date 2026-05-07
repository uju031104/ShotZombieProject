#include "BTTask_Death.h"
#include "Zombie.h"
#include "ZombieAIController.h"

UBTTask_Death::UBTTask_Death()
{
	NodeName = TEXT("Zombie Death");
}

EBTNodeResult::Type UBTTask_Death::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AZombieAIController* ZombieAIController = Cast<AZombieAIController>(OwnerComp.GetAIOwner());
	AZombie* Zombie = Cast<AZombie>(ZombieAIController->GetPawn());
	if (!ZombieAIController || !Zombie)
	{
		return EBTNodeResult::Failed;
	}
	UAnimInstance* AnimInstance = Zombie->GetMesh()->GetAnimInstance();
	if (AnimInstance && Zombie->DeathMontage.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, Zombie->DeathMontage.Num() - 1);
		AnimInstance->Montage_Play(Zombie->DeathMontage[RandomIndex]);
	}

	return EBTNodeResult::Succeeded;
}
