// My project VFX Game

#include "PlayerWheelPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "NiagaraComponent.h"

APlayerWheelPawn::APlayerWheelPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    // --- Sphere Root ---
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// --- Sphere Root (физика) ---
	SphereRoot = CreateDefaultSubobject<USphereComponent>(TEXT("SphereRoot"));
	SphereRoot->SetupAttachment(SceneRoot);
	SphereRoot->SetSimulatePhysics(true);
	SphereRoot->SetCollisionProfileName(TEXT("PhysicsActor"));
	SphereRoot->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereRoot->SetSphereRadius(50.f);
	SphereRoot->SetMassOverrideInKg(NAME_None, 50.f, true);
	SphereRoot->BodyInstance.bLockRotation = false;
	SphereRoot->SetNotifyRigidBodyCollision(true);

	// --- Mesh ---
	SphereMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SphereMesh"));
	SphereMesh->SetupAttachment(SphereRoot);
	SphereMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// --- SpringArm + Camera ---
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(SphereRoot); // привязываем к SphereRoot
	SpringArm->SetUsingAbsoluteRotation(true);
	SpringArm->bUsePawnControlRotation = false;
	if (Camera) Camera->bUsePawnControlRotation = false;
	SpringArm->TargetArmLength = 600.f;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 10.f;
	SpringArm->bDoCollisionTest = true;
	SpringArm->SocketOffset = FVector(0.f, 0.f, 50.f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

    // --- Niagara VFX ---
    WheelTrailVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("WheelTrailVFX"));
    WheelTrailVFX->SetupAttachment(SphereMesh);
    WheelTrailVFX->bAutoActivate = false; // включаем через блюпринт или код при движении

    // Auto Possess Player
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void APlayerWheelPawn::BeginPlay()
{
	Super::BeginPlay();

	if (SphereMesh)
	{
		DynamicWheelMaterial = SphereMesh->CreateAndSetMaterialInstanceDynamic(0);
	}
}

void APlayerWheelPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Получаем скорость шара
	const float Speed = SphereRoot->GetComponentVelocity().Size();

	if (WheelTrailVFX)
	{
		// Включаем/выключаем VFX по порогу
		if (Speed > SpeedThreshold && !WheelTrailVFX->IsActive())
		{
			WheelTrailVFX->Activate();
		}
		else if (Speed < SpeedThreshold && WheelTrailVFX->IsActive())
		{
			WheelTrailVFX->Deactivate();
		}

		// Динамически меняем SpawnRate (нужен User Parameter "SpawnRate" в Niagara)
		WheelTrailVFX->SetFloatParameter(TEXT("SpawnRate"), Speed * 0.1f);
	}
	
	if (DynamicWheelMaterial && SphereMesh)
	{
		float CurrentSpeed  = SphereMesh->GetComponentVelocity().Size();
		float GlowValue = FMath::Clamp(CurrentSpeed  / 2000.f, 0.f, 5.f);
		DynamicWheelMaterial->SetScalarParameterValue(TEXT("GlowIntensity"), GlowValue);
	}
	
}

void APlayerWheelPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &APlayerWheelPawn::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &APlayerWheelPawn::MoveRight);
}


void APlayerWheelPawn::MoveForward(float Value)
{
	if (Value != 0.f && SphereRoot)
	{
		const FVector Force = GetActorForwardVector() * Value * MoveForce;
		SphereRoot->AddForce(Force);

		// Активируем Niagara при движении
		if (WheelTrailVFX && !WheelTrailVFX->IsActive())
		{
			WheelTrailVFX->Activate();
		}
	}
	else if (WheelTrailVFX && WheelTrailVFX->IsActive())
	{
		WheelTrailVFX->Deactivate();
	}
}

void APlayerWheelPawn::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		FVector Force = FVector(0.f, Value * MoveForce, 0.f);
		SphereRoot->AddForce(Force);
	}
}