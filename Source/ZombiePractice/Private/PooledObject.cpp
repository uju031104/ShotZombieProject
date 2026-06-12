#include "PooledObject.h"
#include "MyWorldSubsystem.h"

void UPooledObject::Init(UMyWorldSubsystem* Owner)
{
	bIsPoolActive = false;
	ObjectPool = Owner;
}

void UPooledObject::RecycleSelf()
{
	ObjectPool->RecyclePooledObject(this);

}


void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	if (GetWorld())
	{
		// 월드로부터 직접 서브시스템을 안전하게 호출
		if (UMyWorldSubsystem* PoolSubsystem = GetWorld()->GetSubsystem<UMyWorldSubsystem>())
		{
			PoolSubsystem->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
		}
	}

	Super::OnComponentDestroyed(bDestroyingHierarchy);

}

