#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "WeaponTemplateBase.generated.h"

UCLASS()
class ZOMBIEPRACTICE_API AWeaponTemplateBase : public AWeaponBase
{
	GENERATED_BODY()
	
public:

	virtual void Fire() override;

	// BlueprintNativeEvent 코드, 블루프린트 둘 다 불러올 수 있고 둘 다 구현하고 실행하면 코드가 우선이다.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Reload();

protected:

	UFUNCTION(BlueprintNativeEvent)
	bool CheckAmmo();
	// BlueprintImplementableEvent: 블루프린트로 위임, 그래서 구현부에 그냥 구현하면 오류난다.
	// BlueprintImplementableEvent 얘는 보이지 않는 곳에서 가상함수를 만들어줘서 virtual 못쓴다.
	// 이런 이유들 때문에 이 클래스는 절.대. 건드리면 안된다.
	// 총 어떻게 쏠지 
	UFUNCTION(BlueprintCallable)
	void ProcessFiring();
	// 이펙트 설정
	UFUNCTION(BlueprintImplementableEvent)
	void PlayEffects();
	//총알 업데이트
	UFUNCTION(BlueprintNativeEvent)
	void UpdateAmmo();
};
