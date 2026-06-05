#include "BTTask_MoveAndFaceTarget.h"
#include "ZombieAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Zombie.h"

UBTTask_MoveAndFaceTarget::UBTTask_MoveAndFaceTarget()
{
	NodeName = TEXT("MoveAndFaceTarget");
	AcceptanceRadius = 70.f;

	//bCreateNodeInstance = true;
	// true면 인스턴스별로 자원을 공유하지 않게함(매번 힙 영역에 할당하고 GC에 올림)
	// 인스턴스별로 직접 변수를 할당하여 관리해서 다른 좀비 데이터와 겹치지 않음 대신 성능을 많이 잡아먹음
	// false면 싱글톤 패턴처럼 모두 공유를 함.
	// 변하지 않은 상수 값을 사용하고 BB에서 자원을 받아오는 경우 false로 하면 됨(물론 설정 안하면 기본은 false)
}

EBTNodeResult::Type UBTTask_MoveAndFaceTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AZombieAIController* ZombieAIController = Cast<AZombieAIController>(OwnerComp.GetAIOwner());
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!ZombieAIController || !BlackboardComp)
	{	
		return EBTNodeResult::Failed;
	}

	ACharacter* PlayerCharacter = Cast<ACharacter>(BlackboardComp->GetValueAsObject(BBKeys::TargetActor));
	if (!PlayerCharacter)
	{
		return EBTNodeResult::Failed;
	}

	ZombieAIController->MoveToActor(PlayerCharacter, AcceptanceRadius);
	//UE_LOG(LogTemp, Warning, TEXT("Zombie Move To"));

	return EBTNodeResult::Succeeded;
}

