# ShotZombieProject (ZombiePractice)

언리얼 엔진 5(UE5)를 활용한 좀비 AI 시스템 및 무기 시스템 구현 연습 프로젝트입니다. 
C++을 기반으로 비헤이비어 트리(Behavior Tree)를 활용한 지능형 AI와 라인트레이스 방식의 샷건 시스템을 포함하고 있습니다.

## 🛠 기술 스택
- **Engine**: Unreal Engine 5
- **Language**: C++
- **AI**: Behavior Tree, Blackboard, AI Controller
- **Physics**: Line Trace (Multi-pellet Spread)
- **Animation**: Animation Montage, Blending

---

## 🧟 좀비 AI 시스템 (Zombie AI)

### 1. AZombie (Character)
- **HP 시스템**: `CurrentHP` 필드를 통해 체력을 관리하며 `TakeDamage`를 오버라이드하여 데미지 로직을 처리합니다.
- **애니메이션**: 공격(`AttackMontage`) 및 사망(`DeathMontage`) 시 여러 애니메이션 중 무작위로 재생하는 기능을 갖추고 있습니다.
- **사망 처리**: 체력이 0이 되면 `OnDeath()`를 통해 사망 상태로 전환됩니다.

### 2. AZombieAIController (AIController)
- **대상 추적**: 플레이어와의 거리(`DistanceToPlayer`) 및 시야(`bIsInSight`) 정보를 블랙보드에 실시간으로 갱신합니다.
- **상태 제어**: 블랙보드 키를 기반으로 좀비의 행동 상태(이동, 공격, 사망)를 결정합니다.

### 3. Behavior Tree Tasks
- **BTTask_Attack**: 플레이어 방향으로 부드럽게 회전(`RInterpTo`)하며 공격 애니메이션을 실행합니다.
- **BTTask_MoveAndFaceTarget**: 대상을 향해 이동하면서 지속적으로 타겟을 바라보도록 구현되었습니다.
- **BTTask_Death**: 좀비 사망 시 AI 동작을 중지하고 사망 애니메이션을 처리합니다.

---

## 🔫 무기 시스템 (Weapon System)

### 1. AWeaponBase
- 모든 무기의 기본이 되는 클래스로, 발사 로직(`Fire`), 발사 속도(`RoF`), 유효 거리(`Range`), 데미지(`DamagePerHit`) 등의 공통 속성을 관리합니다.
- 타이머를 이용한 연사 속도 제어 및 탄약 시스템이 포함되어 있습니다.

### 2. ATemplateWeapon_Shotgun
- `AWeaponBase`를 상속받은 실제 구현체입니다.
- **산탄 로직**: `FMath::VRandCone`을 사용하여 샷건 특유의 탄 퍼짐(Pellet Spread)을 구현하였습니다.
- **충돌 감지**: `LineTraceSingleByChannel`을 사용하여 각 탄환의 히트 판정을 처리하며, 디버그 드로잉을 통해 시각적으로 확인 가능합니다.

---

## 📂 프로젝트 구조
- `Source/ZombiePractice/Public & Private`: 주요 C++ 로직 (AI, Weapon, Character)
- `Content/Zombie`: 좀비 관련 에셋 및 블루프린트
- `Content/Sawn_Off_Shotgun`: 샷건 모델 및 텍스처 에셋
- `Content/ThirdPerson`: 기본 플레이어 템플릿 정보

---

## 📝 주요 구현 포인트
- **부드러운 AI 회전**: 공격 중 플레이어를 자연스럽게 바라보게 하기 위해 `TickTask`에서 보간법을 활용한 회전 구현.
- **지능형 AI**: 시야와 거리에 따라 유기적으로 반응하는 비헤이비어 트리 설계.
- **데이터 기반 무기 설정**: 발사 파라미터를 변수화하여 에디터에서 쉽게 조정 가능한 무기 시스템.
