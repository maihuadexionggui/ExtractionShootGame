// Copyright Epic Games, Inc. All Rights Reserved.

#include "ExtractionShooterCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "ExtractionShooter.h"
#include "DrawDebugHelpers.h"
#include "EnemyCharacter.h"
#include "Animation/AnimInstance.h"
#include "Engine/HitResult.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h" 
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "FakeBullet.h"
#include "Components/SkeletalMeshComponent.h" 

AExtractionShooterCharacter::AExtractionShooterCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Camera Boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);

	CameraBoom->TargetArmLength = 800.0f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));

	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bDoCollisionTest = false;


	// Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;


	// Character Movement
	GetCharacterMovement()->bOrientRotationToMovement = false;

	
}

void AExtractionShooterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AExtractionShooterCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AExtractionShooterCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AExtractionShooterCharacter::Look);

		// 攻击测试
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AExtractionShooterCharacter::Attack);

		// 瞄准
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AExtractionShooterCharacter::StartAim);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AExtractionShooterCharacter::StopAim);

		// 射击
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AExtractionShooterCharacter::Fire);
	}
	else
	{
		UE_LOG(LogExtractionShooter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AExtractionShooterCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AExtractionShooterCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AExtractionShooterCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, 45.f, 0); // 或 0 / 90 取决于你的地图

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AExtractionShooterCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AExtractionShooterCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AExtractionShooterCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void  AExtractionShooterCharacter::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		PC->bShowMouseCursor = true;          // 显示鼠标
		PC->bEnableClickEvents = true;
		PC->bEnableMouseOverEvents = true;

		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);

		PC->SetInputMode(InputMode);
	}

	GunMesh = Cast<USkeletalMeshComponent>(GetDefaultSubobjectByName(TEXT("Rifle")));

}

void AExtractionShooterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsAiming)
	{
		RotateToMouse(DeltaTime);
	}

	if (bIsAiming)
	{
		GetCharacterMovement()->MaxWalkSpeed = 300.f;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = 500.f;
	}

}

/******************************************************************************************************/

void AExtractionShooterCharacter::Attack(const FInputActionValue& Value)
{
	FVector Start = GetActorLocation();
	FVector Forward = GetActorForwardVector();
	FVector End = Start + Forward * 200.0f;

	float Radius = 100.0f;

	FHitResult Hit;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->SweepSingleByChannel(
		Hit,
		Start,
		End,
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(Radius),
		Params
	);

	if (bHit)
	{
		HandleHit(Hit);
	}

	DrawDebugSphere(GetWorld(), End, Radius, 12, FColor::Red, false, 1.0f);
}



void AExtractionShooterCharacter::StartAim(const FInputActionValue& Value)
{
	bIsAiming = true;
}

void AExtractionShooterCharacter::StopAim(const FInputActionValue& Value)
{
	bIsAiming = false;
}

void AExtractionShooterCharacter::Fire(const FInputActionValue& Value)
{
	if (!bIsAiming) return;

	FHitResult AimHit;
	if (!GetAimHit(AimHit)) return;

	if (UAnimInstance* AnimInst = GetMesh()->GetAnimInstance())
	{
		if (FireMontage && !AnimInst->Montage_IsPlaying(FireMontage))
		{
			AnimInst->Montage_Play(FireMontage, 1.1f);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("fire1"));

	if (!GunMesh) return;

	UE_LOG(LogTemp, Warning, TEXT("fire2"));

	FVector MuzzleLoc = GunMesh->GetSocketLocation(MuzzleSocketName);

	//目标点
	FVector AimPoint = AimHit.Location;

	//从枪口打过去
	FVector ShootDir = (AimPoint - MuzzleLoc).GetSafeNormal();
	FVector TraceEnd = MuzzleLoc + ShootDir * 10000.0f;

	//命中检测
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit,
		MuzzleLoc,
		TraceEnd,
		ECC_Pawn,
		Params
	);

	FVector EndPoint = bHit ? Hit.Location : TraceEnd;

	//枪口火焰
	if (MuzzleFlashNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			MuzzleFlashNiagara,
			GunMesh,
			MuzzleSocketName,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			true
		);
	}

	GetWorld()->SpawnActor<AFakeBullet>(
		BulletClass,
		MuzzleLoc,
		FRotator::ZeroRotator
	)->Init(MuzzleLoc, EndPoint);

	//击中特效
	if (bHit && Hit.GetActor())
	{
		if (HitEffectNiagara)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				GetWorld(),
				HitEffectNiagara,
				Hit.Location,
				Hit.Normal.Rotation()
			);
		}


		HandleHit(Hit);
	}

	DrawDebugLine(GetWorld(), MuzzleLoc, EndPoint, FColor::Orange, false, 1.0f, 0, 1.5f);
}

void AExtractionShooterCharacter::RotateToMouse(float DeltaTime)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	FVector WorldLocation, WorldDirection;
	PC->DeprojectMousePositionToWorld(WorldLocation, WorldDirection);

	FHitResult Hit;
	FVector Start = WorldLocation;
	FVector End = Start + WorldDirection * 10000.f;

	GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility);

	if (Hit.bBlockingHit)
	{
		FVector Direction = Hit.Location - GetActorLocation();
		Direction.Z = 0;

		FRotator TargetRot = Direction.Rotation();

		//平滑旋转
		FRotator NewRot = FMath::RInterpTo(GetActorRotation(), TargetRot, DeltaTime, 15.f);
		SetActorRotation(NewRot);
	}
}

bool AExtractionShooterCharacter::GetAimHit(FHitResult& OutHit)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return false;

	FVector WorldLocation, WorldDirection;
	PC->DeprojectMousePositionToWorld(WorldLocation, WorldDirection);

	FVector Start = WorldLocation;
	FVector End = Start + WorldDirection * 10000.f;

	return GetWorld()->LineTraceSingleByChannel(
		OutHit,
		Start,
		End,
		ECC_Visibility
	);
}

void AExtractionShooterCharacter::HandleHit(const FHitResult& Hit)
{
	AActor* HitActor = Hit.GetActor();

	if (HitActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hit: %s"), *HitActor->GetName());

		AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(HitActor);

		if (Enemy)
		{
			Enemy->TakeDamage(20);
		}
	}
}
