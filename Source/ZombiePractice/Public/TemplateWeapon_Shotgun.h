#pragma once

#include "CoreMinimal.h"
#include "WeaponTemplateBase.h"
#include "TemplateWeapon_Shotgun.generated.h"

class UCameraShakeBase;

UCLASS()
class ZOMBIEPRACTICE_API ATemplateWeapon_Shotgun : public AWeaponTemplateBase
{
	GENERATED_BODY()

public:
	ATemplateWeapon_Shotgun();

	virtual void Fire() override;
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMeshComp;

	void StartTrace();
};
