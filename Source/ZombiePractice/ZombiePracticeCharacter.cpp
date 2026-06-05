// Copyright Epic Games, Inc. All Rights Reserved.

#include "ZombiePracticeCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "TemplateWeapon_Shotgun.h"
#include "GameFramework/Actor.h"

#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "HealthComponent.h"
#include "Zombie.h"
#include "QuestComponent.h"
#include "MyPlayerState.h"
#include "Blueprint/UserWidget.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AZombiePracticeCharacter

AZombiePracticeCharacter::AZombiePracticeCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)

	OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget"));
	OverheadWidget->SetupAttachment(GetMesh());
	OverheadWidget->SetWidgetSpace(EWidgetSpace::Screen);

	CurrentInteractableActor = nullptr;

	QuestComponent = CreateDefaultSubobject<UQuestComponent>(TEXT("QuestComponent"));
}

int32 AZombiePracticeCharacter::GetHealth() const
{
	UHealthComponent* HealthComponent = GetComponentByClass<UHealthComponent>();
	return HealthComponent->CurrentHealth;
}

void AZombiePracticeCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (WeaponClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		// 월드에 총을 생성
		CurrentWeapon = GetWorld()->SpawnActor<ATemplateWeapon_Shotgun>(WeaponClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

		if (CurrentWeapon)
		{
			// 캐릭터의 메시 컴포넌트에 소켓 이름을 기준으로 부착
			// SnapToTarget을 사용하면 소켓의 위치/회전값에 총이 딱 붙는다
			CurrentWeapon->AttachToComponent(
				GetMesh(),
				FAttachmentTransformRules::SnapToTargetIncludingScale,
				TEXT("WeaponSocket")
			);
		}
	}

	UpdateOverheadHP();

	UHealthComponent* HealthComponent = GetComponentByClass<UHealthComponent>();
	if (HealthComponent)
	{
		HealthComponent->OnHealthDead.AddDynamic(this, &AZombiePracticeCharacter::OnDeath);
		HealthComponent->OnHealthDamaged.AddDynamic(this, &AZombiePracticeCharacter::OnDamaged);
	}

	AMyPlayerState* MyPS = GetPlayerState<AMyPlayerState>();
	if (MyPS)
	{
		MyPS->SetPartyID(100);
	}
}

//////////////////////////////////////////////////////////////////////////
// Input

void AZombiePracticeCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AZombiePracticeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AZombiePracticeCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AZombiePracticeCharacter::Look);

		// Shot
		EnhancedInputComponent->BindAction(ShotAction, ETriggerEvent::Triggered, this, &AZombiePracticeCharacter::Shot);

		// Aim
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AZombiePracticeCharacter::StartAiming);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AZombiePracticeCharacter::StopAiming);

		// Interact 
		EnhancedInputComponent->BindAction(InterAction, ETriggerEvent::Completed, this, &AZombiePracticeCharacter::OnInteract);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AZombiePracticeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 수치 결정
	float TargetArmLength = bIsAiming ? AimArmLength : NormalArmLength;
	FVector TargetOffset = bIsAiming ? AimSocketOffset : NormalSocketOffset;
	float TargetFOV = bIsAiming ? AimFOV : NormalFOV;

	// 보간 처리
	CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetArmLength, DeltaTime, 10.f);
	CameraBoom->SocketOffset = FMath::VInterpTo(CameraBoom->SocketOffset, TargetOffset, DeltaTime, 10.f);
	FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFOV, DeltaTime, 10.f));
}

void AZombiePracticeCharacter::OnInteract()
{
	if (CurrentInteractableActor)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, TEXT("Player Interacted with Cube!"));

		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC && QuestWidgetClass)
		{
			UUserWidget* QuestWidget = CreateWidget<UUserWidget>(GetWorld(), QuestWidgetClass);
			if (QuestWidget)
			{
				// UI설정
				QuestWidget->AddToViewport();
				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(QuestWidget->GetCachedWidget());
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
		}
	}
}

void AZombiePracticeCharacter::SetCurrentInteractableActor(AActor* InActor) 
{ 
	CurrentInteractableActor = InActor; 
}

UQuestComponent* AZombiePracticeCharacter::GetQuestComponent() const
{
	return QuestComponent;
}

void AZombiePracticeCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AZombiePracticeCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AZombiePracticeCharacter::Shot(const FInputActionValue& Value)
{
	if (Value.Get<bool>())
	{
		if (CurrentWeapon)
		{
			CurrentWeapon->Fire();
		}

		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			APlayerCameraManager* CameraManager = PC->PlayerCameraManager;
			if (CameraManager)
			{
				PC->PlayerCameraManager->StartCameraShake(FireShakeClass);
			}
		}
	}
}

void AZombiePracticeCharacter::StartAiming()
{
	bIsAiming = true;
	bUseControllerRotationYaw = true;
	GetCharacterMovement()->bOrientRotationToMovement = false;
	// 이동 속도 저하
	GetCharacterMovement()->MaxWalkSpeed = 200.f;
}

void AZombiePracticeCharacter::StopAiming()
{
	bIsAiming = false;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	// 원래 속도로 복구
	GetCharacterMovement()->MaxWalkSpeed = 600.f;
}

void AZombiePracticeCharacter::OnDeath(AController* InInstigator)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("You Died"));

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && DeathMontage.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, DeathMontage.Num() - 1);
		AnimInstance->Montage_Play(DeathMontage[RandomIndex]);
	}
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	SetLifeSpan(3.0f);
}

void AZombiePracticeCharacter::OnDamaged(float NewHealth, float MaxHealth, float HealthChange)
{
	UpdateOverheadHP();
}

void AZombiePracticeCharacter::UpdateOverheadHP()
{
	if (!OverheadWidget)
	{
		return;
	}

	UUserWidget* OverheadWidgetInstance = OverheadWidget->GetUserWidgetObject();

	if (!OverheadWidgetInstance)
	{
		return;
	}

	if (UTextBlock* HPText = Cast<UTextBlock>(OverheadWidgetInstance->GetWidgetFromName("OverheadHP")))
	{
		HPText->SetText(FText::FromString(FString::Printf(TEXT("%d / 100"), GetHealth())));
	}
}
