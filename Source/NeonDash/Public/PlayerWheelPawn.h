// My project VFX Game

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PlayerWheelPawn.generated.h"

UCLASS()
class NEONDASH_API APlayerWheelPawn : public APawn
{
	GENERATED_BODY()

public:
	APlayerWheelPawn();

	virtual void Tick(float DeltaTime) override;



protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class
		UInputComponent* PlayerInputComponent) override;

	// --- Компоненты ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<class USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<class USphereComponent> SphereRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<class UStaticMeshComponent> SphereMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<class UCameraComponent> Camera;

	// --- Niagara VFX ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="VFX")
	TObjectPtr<class UNiagaraComponent> WheelTrailVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="VFX")
	float SpeedThreshold = 50.f;

	// --- Движение ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
	float MoveForce = 5000.f; //

	// ---Material ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Material")
	UMaterialInstanceDynamic* DynamicWheelMaterial;

private:
	void MoveForward(float Value);
	void MoveRight(float Value);
};
