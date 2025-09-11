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
	SphereRoot->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereRoot->SetSphereRadius(50.f);
	SphereRoot->SetMassOverrideInKg(NAME_None, 50.f, true);
	SphereRoot->BodyInstance.bLockRotation = false;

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
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 10.f;
	SpringArm->bDoCollisionTest = true;
	SpringArm->SocketOffset = FVector(0.f, 0.f, 50.f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

    // --- Niagara VFX ---
    WheelTrailVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("WheelTrailVFX"));
    WheelTrailVFX->SetupAttachment(SphereRoot);
    WheelTrailVFX->bAutoActivate = false; // включаем через блюпринт или код при движении

    // Auto Possess Player
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void APlayerWheelPawn::BeginPlay()
{
    Super::BeginPlay();
}

void APlayerWheelPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &APlayerWheelPawn::MoveForward);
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