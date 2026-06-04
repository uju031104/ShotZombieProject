#include "QuestCube.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "ZombiePracticeCharacter.h" 

AQuestCube::AQuestCube()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetBoxExtent(FVector(100.f, 100.f, 100.f)); // 감지 범위
	CollisionBox->SetCollisionProfileName(TEXT("Trigger"));   // 겹침이 가능한 트리거 프로필

	CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
	CubeMesh->SetupAttachment(RootComponent);
}

void AQuestCube::BeginPlay()
{
	Super::BeginPlay();

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AQuestCube::OnOverlapBegin);
	CollisionBox->OnComponentEndOverlap.AddDynamic(this, &AQuestCube::OnOverlapEnd);
}

// 플레이어가 범위 안에 들어옴
void AQuestCube::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor)
	{
		AZombiePracticeCharacter* Player = Cast<AZombiePracticeCharacter>(OtherActor);
		if (Player)
		{
			// 큐브와 상호작용 한다고 알림
			Player->SetCurrentInteractableActor(this);
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Press E to Interact!"));
		}
	}
}

// 플레이어가 범위를 벗어남
void AQuestCube::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor)
	{
		AZombiePracticeCharacter* Player = Cast<AZombiePracticeCharacter>(OtherActor);
		if (Player)
		{
			// 상호작용하지 않았으므로 nullptr
			Player->SetCurrentInteractableActor(nullptr);
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::White, TEXT("Left Quest Cube Area"));
		}
	}
}