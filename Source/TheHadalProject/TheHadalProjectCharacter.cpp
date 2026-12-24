// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#include "TheHadalProjectCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TheHadalProject.h"
#include "InteractableInterface.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "UI/CommsHelmStationWidget.h"
#include "UI/SonarStationWidget.h"
#include "GameFramework/PlayerController.h"

ATheHadalProjectCharacter::ATheHadalProjectCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	static ConstructorHelpers::FObjectFinder<UInputAction> InteractActionAsset(TEXT("/Game/Input/Actions/IA_Interact.IA_Interact"));
	if (InteractActionAsset.Succeeded())
	{
		InteractAction = InteractActionAsset.Object;
	}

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
}

void ATheHadalProjectCharacter::BeginPlay()
{
	Super::BeginPlay();
	HideInteractionPrompt();
}

void ATheHadalProjectCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateInteractionTarget();
}

void ATheHadalProjectCharacter::UpdateInteractionTarget()
{
	if (ActiveStationWidget && ActiveStationWidget->IsInViewport())
	{
		ClearInteractionTarget();
		return;
	}

	if (!FirstPersonCameraComponent || !GetWorld())
	{
		ClearInteractionTarget();
		return;
	}

	const FVector TraceStart = FirstPersonCameraComponent->GetComponentLocation();
	const FVector TraceEnd = TraceStart + FirstPersonCameraComponent->GetForwardVector() * InteractionTraceDistance;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(FirstPersonInteractionTrace), true, this);
	FHitResult Hit;
	AActor* HitActor = GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, QueryParams)
		? Hit.GetActor() : nullptr;
	UPrimitiveComponent* HitComponent = Hit.GetComponent();

	if (!HitActor || !HitComponent || !HitActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
	{
		ClearInteractionTarget();
		return;
	}

	if (CurrentInteractableActor == HitActor && CurrentInteractableComponent == HitComponent)
	{
		return;
	}

	CurrentInteractableActor = HitActor;
	CurrentInteractableComponent = HitComponent;
	ShowInteractionPrompt(IInteractableInterface::Execute_GetInteractionPrompt(HitActor, HitComponent));
}

void ATheHadalProjectCharacter::ClearInteractionTarget()
{
	if (CurrentInteractableActor || CurrentInteractableComponent)
	{
		CurrentInteractableActor = nullptr;
		CurrentInteractableComponent = nullptr;
		HideInteractionPrompt();
	}
}

void ATheHadalProjectCharacter::InteractInput()
{
	if (CurrentInteractableActor && CurrentInteractableComponent &&
		CurrentInteractableActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
	{
		if (CurrentInteractableComponent->GetFName() == FName(TEXT("SM_Submarine_ControlPanel_Comms")))
		{
			OpenStation(UCommsHelmStationWidget::StaticClass());
			return;
		}

		if (CurrentInteractableComponent->GetFName() == FName(TEXT("SM_Submarine_ControlPanel_Sonar")))
		{
			OpenStation(USonarStationWidget::StaticClass());
			return;
		}

		IInteractableInterface::Execute_Interact(CurrentInteractableActor, this, CurrentInteractableComponent);
	}
}

void ATheHadalProjectCharacter::OpenStation(TSubclassOf<UUserWidget> StationClass)
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController || (ActiveStationWidget && ActiveStationWidget->IsInViewport()))
	{
		return;
	}

	// Clearing the target also forgets which actor this station belongs to, so keep it.
	AActor* StationOwner = CurrentInteractableActor;
	ClearInteractionTarget();
	ActiveStationWidget = CreateWidget<UUserWidget>(PlayerController, StationClass);
	if (!ActiveStationWidget)
	{
		return;
	}

	if (USonarStationWidget* SonarStation = Cast<USonarStationWidget>(ActiveStationWidget))
	{
		SonarStation->SetSubmarine(StationOwner);
	}
	else if (UCommsHelmStationWidget* HelmStation = Cast<UCommsHelmStationWidget>(ActiveStationWidget))
	{
		HelmStation->SetSubmarine(StationOwner);
	}

	ActiveStationWidget->AddToViewport(10);
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(ActiveStationWidget->TakeWidget());
	PlayerController->SetInputMode(InputMode);
	PlayerController->bShowMouseCursor = false;
}

void ATheHadalProjectCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ATheHadalProjectCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ATheHadalProjectCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATheHadalProjectCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATheHadalProjectCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ATheHadalProjectCharacter::LookInput);

		// Interact with the currently focused component.
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ATheHadalProjectCharacter::InteractInput);
	}
	else
	{
		UE_LOG(LogTheHadalProject, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void ATheHadalProjectCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ATheHadalProjectCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ATheHadalProjectCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ATheHadalProjectCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ATheHadalProjectCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void ATheHadalProjectCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}
