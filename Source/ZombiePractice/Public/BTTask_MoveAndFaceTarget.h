#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_MoveAndFaceTarget.generated.h"

UCLASS()
class ZOMBIEPRACTICE_API UBTTask_MoveAndFaceTarget : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_MoveAndFaceTarget();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	float AcceptanceRadius;
};
