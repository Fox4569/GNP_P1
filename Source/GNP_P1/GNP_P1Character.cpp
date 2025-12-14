// Copyright Epic Games, Inc. All Rights Reserved.

#include "GNP_P1Character.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GNP_P1.h"
#include "TimerManager.h"
#include <Kismet/GameplayStatics.h>
#include "CableComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"

AGNP_P1Character::AGNP_P1Character()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;

	/** Grappling Hook Variables */

	//Create the cable component and attach it to the character's camera
	GrappleCable = CreateDefaultSubobject<UCableComponent>(TEXT("Grappling Line"));
	GrappleCable->SetupAttachment(FirstPersonCameraComponent);
	GrappleCable->SetVisibility(false);

	//Create the component which will be placed at the end of the cable
	HookObject = CreateDefaultSubobject<USceneComponent>(TEXT("HookObject"));
	HookObject->SetVisibility(false);

}

void AGNP_P1Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (isGrappling) {
		GetCharacterMovement()->AddForce((GrabPoint - GetActorLocation()).GetSafeNormal() * 100000);
	}
}

void AGNP_P1Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AGNP_P1Character::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AGNP_P1Character::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGNP_P1Character::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGNP_P1Character::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AGNP_P1Character::LookInput);

		// Slow Time
		EnhancedInputComponent->BindAction(SlowTimeAction, ETriggerEvent::Triggered, this, &AGNP_P1Character::SlowTime);

		//Grappling Hook
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AGNP_P1Character::Interact);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &AGNP_P1Character::StopInteract);
	}
	else
	{
		UE_LOG(LogGNP_P1, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void AGNP_P1Character::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AGNP_P1Character::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AGNP_P1Character::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AGNP_P1Character::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AGNP_P1Character::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AGNP_P1Character::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

//Slow Down Time Function

void AGNP_P1Character::SlowTime()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), TimeDilation);
	GetWorldTimerManager().SetTimer(SlowHandle, this, &AGNP_P1Character::RestoreTime, (SlowTimeDuration * TimeDilation), false);
}

void AGNP_P1Character::RestoreTime()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);
	GetWorldTimerManager().ClearTimer(SlowHandle);
}

//Grappling Hook Functions

void AGNP_P1Character::Interact()
{
	//Get Camera Component
	UCameraComponent* Cam = GetFirstPersonCameraComponent();

	//Line Trace starts in the location of the camera component
	FVector Start = Cam->GetComponentLocation();

	//Line Trace ends on a MaxLineDistance away in whatever direction the character's camera is looking
	FVector End = Start + MaxLineDistance * Cam->GetForwardVector();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FHitResult HitResult;

	//Raycast to see if any object was hit, based on the previously calculated start and end points.
	bool HasHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_GameTraceChannel2, Params);

	//If the line trace hit an object and the player isn't currently grappling
	if (HasHit && !isGrappling) {
		isGrappling = true;
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Flying);
		GrappleCable->SetVisibility(true);
		GrabPoint = HitResult.ImpactPoint;

		//Defining the world location of the hook object at the GrabPoint
		HookObject->SetWorldLocation(GrabPoint);

		//Attach the end of the cable to the HookObject
		GrappleCable->SetAttachEndToComponent(HookObject);
	}
}

void AGNP_P1Character::StopInteract()
{
	isGrappling = false;
	if (!GetCharacterMovement()->IsFalling()) {
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Falling);
	}
	GrappleCable->SetVisibility(false);
}