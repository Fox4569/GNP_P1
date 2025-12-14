// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "GNP_P1Character.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class AGNP_P1Character : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;

	/** Slow time input action */
	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* SlowTimeAction;

	/** Interact input action */
	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* InteractAction;

	/** Time scale dilation */
	UPROPERTY(EditAnywhere, Category = "SlowTime")
	float TimeDilation = .1f;

	/** Slow Time Duration */
	UPROPERTY(EditAnywhere, Category = "SlowTime")
	float SlowTimeDuration = 3.f;

	FTimerHandle SlowHandle;

	/** Grapple Cable component */
	UPROPERTY(EditAnywhere, Category = "Grappling", meta = (AllowPrivateAccess = "true"))
	class UCableComponent* GrappleCable;

	/** Hook Point component */
	UPROPERTY(EditAnywhere, Category = "Grappling", meta = (AllowPrivateAccess = "true"))

	class USceneComponent* HookObject;

	/** Grappling hook max line distance */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grappling")

	float MaxLineDistance = 1600.f;

	/** Controls if the player is currently grappling */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grappling", meta = (allowprivateaccess = true))

	bool isGrappling = false;

	/** Vector with the end location of the cable */
	FVector GrabPoint;

public:
	AGNP_P1Character();

protected:
	void Tick(float DeltaTime);

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();


	/* Responsible for slowing down time and starting the timer. */
	void SlowTime();

	/* Clear the timer */
	void RestoreTime();

	/* Responsible for activate the grappling hook */
	void Interact();

	/* Responsible for cleaning grappling hook's variables */
	void StopInteract();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};

