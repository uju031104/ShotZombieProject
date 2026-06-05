# ShotZombieProject (ZombiePractice)

언리얼 엔진 5(UE5)를 활용한 좀비 AI 시스템, 무기 시스템, 그리고 퀘스트 시스템이 통합된 액션 게임 개발 연습 프로젝트입니다. 
C++ 기반의 컴포넌트 중심 설계를 통해 확장성 있는 기능을 구현하고 있습니다.

## 🛠 기술 스택
- **Engine**: Unreal Engine 5
- **Language**: C++
- **Architecture**: Actor Component-based Design
- **AI**: Behavior Tree, Blackboard, AI Controller
- **UI**: UMG (User Widget), Widget Component
- **Physics**: Line Trace (Multi-pellet Spread, Melee Detection)

---

## 🧟 좀비 AI 및 공격 시스템 (Zombie System)

### 1. AZombie (Character)
- **컴포넌트 구조**: `UZombieAttackComponent`를 포함하여 공격 로직을 분리하였습니다.
- **사망 처리**: `UHealthComponent`와 연동되어 사망 시 `OnDeath`가 호출되며, 무작위 사망 애니메이션 재생 및 콜리전 제거 처리가 이루어집니다.

### 2. UZombieAttackComponent (New)
- **Melee Trace**: 노티파이 스테이트(ANS)를 통해 정교한 근접 공격 판정을 수행합니다 (`StartMeleeTrace`, `ExecuteMeleeTrace`).
- **Radial Slam**: 특정 지점에 범위 데미지를 입히는 강력한 공격 패턴을 지원합니다.

### 3. 지능형 AI 제어
- **AZombieAIController**: 플레이어 감지 및 거리 기반 상태 업데이트.
- **Behavior Tree**: 
    - `BTTask_Attack`: 플레이어 방향 보간 회전 및 공격 수행.
    - `BTTask_MoveAndFaceTarget`: 이동 중 지속적인 타겟 주시.

---

## 🔫 무기 및 전투 시스템 (Combat System)

### 1. 무기 클래스 계층 (Weapon Hierarchy)
- **AWeaponBase**: 무기의 기본 속성(연사력, 사거리, 데미지) 관리.
- **AWeaponTemplateBase**: 재장전(`Reload`), 탄환 체크(`CheckAmmo`), 이펙트 재생(`PlayEffects`) 등 확장된 기능 제공.
- **ATemplateWeapon_Shotgun**: 샷건 특유의 탄 퍼짐(`VRandCone`)과 멀티 펠릿 라인트레이스 구현.

### 2. 플레이어 전투 기능
- **조준 시스템 (Aiming)**: 우클릭 시 카메라 FOV 축소, 암 길이 조정 및 소켓 오프셋 변경을 통한 줌인 효과.
- **반동 효과**: 사격 시 `CameraShake`를 적용하여 타격감 향상.

---

## 🏥 체력 및 퀘스트 시스템 (Core Components)

### 1. UHealthComponent (New)
- **범용 데미지 처리**: `OnTakeAnyDamage` 델리게이트를 바인딩하여 모든 액터에서 사용 가능한 체력 관리 시스템.
- **상태 알림**: `OnHealthDamaged`, `OnHealthDead` 델리게이트를 통해 UI 및 게임 로직에 상태 변화 전달.

### 2. 퀘스트 및 상호작용 (Quest System)
- **UQuestComponent**: 좀비 처치 횟수 추적 및 퀘스트 활성화 상태 관리.
- **AQuestCube**: 플레이어와 겹칠 때 상호작용 가능한 프롬프트를 제공하고 퀘스트를 트리거하는 물리 액터.
- **상호작용**: 'E' 키를 통해 `CurrentInteractableActor`와 상호작용하여 퀘스트 수락 가능.
- **UI 연동**: `QuestWindowWidget`을 통해 현재 진행 상황(Kill Count) 실시간 표시.
- **PlayerState**: `PlayerState`를 사용해서 파티원 ID를 세팅하고 퀘스트를 같이 깰 수 있는 기능을 추가.

---

## 📂 프로젝트 구조
- `Source/ZombiePractice/`: 주요 C++ 로직
    - `Public/Private`: 컴포넌트(Health, Quest, Attack), 무기, AI 관련 소스
    - `ZombiePracticeCharacter`: 플레이어 입력 및 조준/상호작용 로직
- `Content/`: 블루프린트, 애니메이션 몽타주, 무기 모델링 및 UI 위젯 에셋

---

## 📝 주요 구현 포인트
- **컴포넌트화**: 체력, 공격, 퀘스트 로직을 컴포넌트로 분리하여 유지보수성 및 재사용성 극대화.
- **델리게이트 활용**: 이벤트 기반 설계를 통해 클래스 간 결합도를 낮춤.
- **데이터 기반 연출**: 카메라 흔들림, 애니메이션 몽타주, FOV 보간 등을 통한 시각적 피드백 강화.
