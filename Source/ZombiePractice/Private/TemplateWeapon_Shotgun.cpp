#include "TemplateWeapon_Shotgun.h"
#include "Kismet/GameplayStatics.h"
#include "ZombiePracticeCharacter.h"


ATemplateWeapon_Shotgun::ATemplateWeapon_Shotgun()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.SetTickFunctionEnable(false);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(Root);

	RoF = 10.f;
}

void ATemplateWeapon_Shotgun::Fire()
{
	Super::Fire();
	StartTrace();
}

void ATemplateWeapon_Shotgun::Tick(float DeltaTime)
{
	// Fire 확인용
	//Fire();
}

void ATemplateWeapon_Shotgun::StartTrace()
{
	int32 PelletCount = 8; // 탄 개수
	float SpreadAngle = 20.0f; // 탄 퍼짐

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(GetOwner());


	// 수업에서 블루프린트로 배운 원형으로 퍼지는 방식
	FVector StartLocation = GetActorLocation();
	FVector MuzzleForward = GetActorRightVector();
	float SpreadRadius = FMath::DegreesToRadians(SpreadAngle); // 각도를 라디안으로 변환

	AZombiePracticeCharacter* Player = Cast<AZombiePracticeCharacter>(GetOwner());

	if (!Player)
	{
		UE_LOG(LogTemp, Warning, TEXT("No Player"));
		return;
	}

	AController* PlayerController = Player->GetController();
	if (!PlayerController)
	{
		UE_LOG(LogTemp, Warning, TEXT("No PlayerController"));
		return;
	}


	for (int32 i = 0; i < PelletCount; ++i)
	{
		// MuzzleForward를 중심으로 SpreadRadius(라디안)만큼 원형으로 퍼진 랜덤 벡터 생성
		FVector PelletDirection = FMath::VRandCone(MuzzleForward, SpreadRadius);

		FVector EndLocation = StartLocation + (PelletDirection * Range);

		FHitResult HitResult;
		bool bIsHit = GetWorld()->LineTraceSingleByChannel(
			HitResult,
			GetActorLocation(),
			EndLocation,
			ECC_Visibility,
			QueryParams
		);

		DrawDebugLine(GetWorld(), GetActorLocation(), EndLocation, FColor::Green);

		if (bIsHit)
		{
			AActor* HitActor = HitResult.GetActor();
			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(
					HitActor,
					10.f,
					PlayerController,
					this,
					UDamageType::StaticClass()
					);

				//GEngine->AddOnScreenDebugMessage(-1, 4.f, FColor::Red, FString::Printf(TEXT("Number%d Pellet Hits %s!!!"), i + 1, *HitActor->GetName()));
				DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 2.f, 12, FColor::Red, false, 0.3f);
			}
		}
	}
}
