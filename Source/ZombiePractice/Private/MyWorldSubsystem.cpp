#include "MyWorldSubsystem.h"
#include "PooledObject.h"
#include "Engine/World.h"
#include "Engine/DataTable.h"


void UMyWorldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// 데이터 테이블 로드
	UDataTable* PoolTable = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, TEXT("/Game/Data/DT_ObjectPoolConfig")));

	if (PoolTable)
	{
		TArray<FPooledObjectData*> AllRows;
		PoolTable->GetAllRows<FPooledObjectData>(TEXT(""), AllRows);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (FPooledObjectData* Row : AllRows)
		{
			if (!Row) continue;

			// 서브시스템 내부의 설정 데이터 배열에 복사 보관
			PooledObjectData.Add(*Row);

			// 실제 컴포넌트(액터)들이 들어갈 단일 풀 생성
			FSingleObjectPool CurrentPool;

			SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *Row->ActorName));
			SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;

			// 설정된 PoolSize 만큼 미리 액터 생성 (Warm-up)
			for (int32 ObjectIndex = 0; ObjectIndex < Row->PoolSize; ++ObjectIndex)
			{
				AActor* SpawnedActor = GetWorld()->SpawnActor(
					Row->ActorTemplate,
					&FVector::ZeroVector,
					&FRotator::ZeroRotator,
					SpawnParams
				);

				if (SpawnedActor)
				{
					SpawnedActor->SetActorLabel(SpawnedActor->GetName());

					// 컴포넌트 부착 및 초기화
					UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
					PoolComp->RegisterComponent();
					SpawnedActor->AddInstanceComponent(PoolComp);
					PoolComp->Init(this); // 중요: 서브시스템 자신(this)을 전달

					CurrentPool.PooledObjects.Add(PoolComp);

					// 초기 비활성화 상태 설정
					SpawnedActor->SetActorHiddenInGame(true);
					SpawnedActor->SetActorEnableCollision(false);
					SpawnedActor->SetActorTickEnabled(false);
				}
			}

			Pools.Add(CurrentPool);
		}
	}
}

void UMyWorldSubsystem::Deinitialize()
{
	// 월드 종료 시 모든 액터 안전하게 파괴
	for (auto& SinglePool : Pools)
	{
		for (UPooledObject* Comp : SinglePool.PooledObjects)
		{
			if (Comp && Comp->GetOwner())
			{
				Comp->GetOwner()->Destroy();
			}
		}
	}
	Pools.Empty();
	PooledObjectData.Empty();

	Super::Deinitialize();
}

AActor* UMyWorldSubsystem::GetPooledActor(FString Name)
{
	int32 CurrentPoolIndex = -1;
	for (int32 i = 0; i < PooledObjectData.Num(); ++i)
	{
		if (PooledObjectData[i].ActorName == Name) { CurrentPoolIndex = i; break; }
	}

	if (CurrentPoolIndex == -1) return nullptr;

	int32 FirstAvailable = -1;
	TArray<UPooledObject*>& ObjectList = Pools[CurrentPoolIndex].PooledObjects;

	for (int32 i = 0; i < ObjectList.Num(); ++i)
	{
		if (ObjectList[i] != nullptr)
		{
			if (!ObjectList[i]->bIsPoolActive) { FirstAvailable = i; break; }
		}
		else
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailable = i;
			break;
		}
	}

	if (FirstAvailable >= 0)
	{
		UPooledObject* ToReturn = ObjectList[FirstAvailable];
		ToReturn->bIsPoolActive = true;
		OnPoolerCleanup.AddUniqueDynamic(ToReturn, &UPooledObject::RecycleSelf);

		AActor* TargetActor = ToReturn->GetOwner();
		TargetActor->SetActorHiddenInGame(false);
		TargetActor->SetActorEnableCollision(true);
		TargetActor->SetActorTickEnabled(true);
		TargetActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

		return TargetActor;
	}

	if (!PooledObjectData[CurrentPoolIndex].bCanGrow)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[CurrentPoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(
		PooledObjectData[CurrentPoolIndex].ActorTemplate,
		&FVector::ZeroVector,
		&FRotator::ZeroRotator,
		SpawnParams
	);

	if (SpawnedActor)
	{
		SpawnedActor->SetActorLabel(SpawnedActor->GetName());
		UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
		PoolComp->RegisterComponent();
		SpawnedActor->AddInstanceComponent(PoolComp);

		PoolComp->Init(this);
		Pools[CurrentPoolIndex].PooledObjects.Add(PoolComp);
		PoolComp->bIsPoolActive = true;

		OnPoolerCleanup.AddUniqueDynamic(PoolComp, &UPooledObject::RecycleSelf);
	}

	return SpawnedActor;
}

void UMyWorldSubsystem::RecycleActor(AActor* PooledActor)
{
	if (!IsValid(PooledActor)) return;

	if (UPooledObject* PoolCompRef = Cast<UPooledObject>(PooledActor->GetComponentByClass(UPooledObject::StaticClass())))
	{
		RecyclePooledObject(PoolCompRef);
	}
}

void UMyWorldSubsystem::RecyclePooledObject(UPooledObject* PoolCompRef)
{
	if (!PoolCompRef) return;

	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);
	PoolCompRef->bIsPoolActive = false;

	AActor* ReturningActor = PoolCompRef->GetOwner();
	if (IsValid(ReturningActor))
	{
		ReturningActor->SetActorHiddenInGame(true);
		ReturningActor->SetActorEnableCollision(false);
		ReturningActor->SetActorTickEnabled(false);
	}
}

void UMyWorldSubsystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}

void UMyWorldSubsystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(
		PooledObjectData[PoolIndex].ActorTemplate,
		&FVector::ZeroVector,
		&FRotator::ZeroRotator,
		SpawnParams
	);

	if (SpawnedActor)
	{
		SpawnedActor->SetActorLabel(SpawnedActor->GetName());

		UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
		PoolComp->RegisterComponent();
		SpawnedActor->AddInstanceComponent(PoolComp);

		PoolComp->Init(this);
		Pools[PoolIndex].PooledObjects.Insert(PoolComp, PositionIndex);

		SpawnedActor->SetActorHiddenInGame(true);
		SpawnedActor->SetActorEnableCollision(false);
		SpawnedActor->SetActorTickEnabled(false);
	}
}