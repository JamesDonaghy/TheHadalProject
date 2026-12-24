// Copyright Epic Games, Inc. All Rights Reserved.

#include "SubmarineMovementComponent.h"

#include "Components/ChildActorComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "InputCoreTypes.h"

USubmarineMovementComponent::USubmarineMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	InitBoxExtent(FVector(700.0f, 250.0f, 200.0f));
}

void USubmarineMovementComponent::OnRegister()
{
	Super::OnRegister();

	// Movement uses an explicit world sweep with this box shape. Keep the component itself
	// non-colliding so it cannot block the player or the submarine's interior actors.
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetGenerateOverlapEvents(false);
	SetHiddenInGame(true);
	SetCanEverAffectNavigation(false);
}

void USubmarineMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!bEnableTemporaryTestControls)
	{
		return;
	}

	AActor* Owner = GetOwner();
	APlayerController* PlayerController = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!Owner || !PlayerController)
	{
		return;
	}

	Owner->EnableInput(PlayerController);
	if (UInputComponent* InputComponent = Owner->InputComponent)
	{
		InputComponent->BindKey(EKeys::Up, IE_Pressed, this, &USubmarineMovementComponent::ForwardPressed);
		InputComponent->BindKey(EKeys::Up, IE_Released, this, &USubmarineMovementComponent::ForwardReleased);
		InputComponent->BindKey(EKeys::Down, IE_Pressed, this, &USubmarineMovementComponent::ReversePressed);
		InputComponent->BindKey(EKeys::Down, IE_Released, this, &USubmarineMovementComponent::ReverseReleased);

		InputComponent->BindKey(EKeys::Left, IE_Pressed, this, &USubmarineMovementComponent::TurnLeftPressed);
		InputComponent->BindKey(EKeys::Left, IE_Released, this, &USubmarineMovementComponent::TurnLeftReleased);
		InputComponent->BindKey(EKeys::Right, IE_Pressed, this, &USubmarineMovementComponent::TurnRightPressed);
		InputComponent->BindKey(EKeys::Right, IE_Released, this, &USubmarineMovementComponent::TurnRightReleased);

		InputComponent->BindKey(EKeys::PageUp, IE_Pressed, this, &USubmarineMovementComponent::SurfacePressed);
		InputComponent->BindKey(EKeys::PageUp, IE_Released, this, &USubmarineMovementComponent::SurfaceReleased);
		InputComponent->BindKey(EKeys::PageDown, IE_Pressed, this, &USubmarineMovementComponent::DivePressed);
		InputComponent->BindKey(EKeys::PageDown, IE_Released, this, &USubmarineMovementComponent::DiveReleased);
	}
}

void USubmarineMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bEnableTemporaryTestControls)
	{
		StopMovement();
		if (AActor* Owner = GetOwner())
		{
			Owner->DisableInput(GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr);
		}
	}

	Super::EndPlay(EndPlayReason);
}

void USubmarineMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Propulsion replaces the manual forward and turn input while it is engaged.
	float Forward = ForwardInput;
	float Turn = TurnInput;
	if (bPropulsionEngaged)
	{
		Forward = FMath::Clamp(Throttle, -1.0f, 1.0f);

		// Turn the shorter way, easing off on the last frame so the bow stops on the target heading.
		const float HeadingError = FMath::FindDeltaAngleDegrees(GetHeading(), TargetHeading);
		const float MaxTurnThisFrame = TurnRate * DeltaTime;
		Turn = MaxTurnThisFrame > 0.0f ? FMath::Clamp(HeadingError / MaxTurnThisFrame, -1.0f, 1.0f) : 0.0f;
	}

	AActor* Owner = GetOwner();
	if (!Owner || DeltaTime <= 0.0f || (FMath::IsNearlyZero(Forward) && FMath::IsNearlyZero(Turn) && FMath::IsNearlyZero(VerticalInput)))
	{
		return;
	}

	const FVector CurrentLocation = Owner->GetActorLocation();
	const FRotator CurrentRotation = Owner->GetActorRotation();
	// The submarine model is built with its bow along the actor's +Y axis.
	const FVector ForwardDelta = Owner->GetActorRightVector() * (Forward * ForwardSpeed * DeltaTime);
	const FVector VerticalDelta = FVector::UpVector * (VerticalInput * VerticalSpeed * DeltaTime);
	const FVector TargetLocation = CurrentLocation + ForwardDelta + VerticalDelta;
	const FRotator TargetRotation = CurrentRotation + FRotator(0.0f, Turn * TurnRate * DeltaTime, 0.0f);

	const FVector StartBoxLocation = GetComponentLocation();
	const FQuat TargetBoxRotation = TargetRotation.Quaternion() * GetRelativeRotation().Quaternion();
	const FTransform TargetActorTransform(TargetRotation, TargetLocation, Owner->GetActorScale3D());
	const FVector TargetBoxLocation = TargetActorTransform.TransformPosition(GetRelativeLocation());

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SubmarineMovement), false, Owner);
	QueryParams.AddIgnoredActor(Owner);
	TArray<UChildActorComponent*> ChildActorComponents;
	Owner->GetComponents<UChildActorComponent>(ChildActorComponents);
	for (const UChildActorComponent* ChildActorComponent : ChildActorComponents)
	{
		if (AActor* ChildActor = ChildActorComponent->GetChildActor())
		{
			QueryParams.AddIgnoredActor(ChildActor);
		}
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FHitResult Hit;
	const bool bBlocked = World->SweepSingleByChannel(
		Hit,
		StartBoxLocation,
		TargetBoxLocation,
		TargetBoxRotation,
		ECC_WorldDynamic,
		FCollisionShape::MakeBox(GetScaledBoxExtent()),
		QueryParams);

	if (!bBlocked || !Hit.IsValidBlockingHit())
	{
		Owner->SetActorLocationAndRotation(TargetLocation, TargetRotation, false, nullptr, ETeleportType::None);
	}
}

void USubmarineMovementComponent::SetMovementInput(float Forward, float Turn, float Vertical)
{
	ForwardInput = FMath::Clamp(Forward, -1.0f, 1.0f);
	TurnInput = FMath::Clamp(Turn, -1.0f, 1.0f);
	VerticalInput = FMath::Clamp(Vertical, -1.0f, 1.0f);
}

void USubmarineMovementComponent::StopMovement()
{
	bPropulsionEngaged = false;
	SetMovementInput(0.0f, 0.0f, 0.0f);
}

float USubmarineMovementComponent::GetHeading() const
{
	// The bow points along the actor's +Y axis, 90 degrees clockwise from its yaw.
	const AActor* Owner = GetOwner();
	return Owner ? FRotator::ClampAxis(Owner->GetActorRotation().Yaw + 90.0f) : 0.0f;
}

void USubmarineMovementComponent::ForwardPressed()
{
	ForwardInput = 1.0f;
}

void USubmarineMovementComponent::ReversePressed()
{
	ForwardInput = -1.0f;
}

void USubmarineMovementComponent::TurnLeftPressed()
{
	TurnInput = -1.0f;
}

void USubmarineMovementComponent::TurnRightPressed()
{
	TurnInput = 1.0f;
}

void USubmarineMovementComponent::DivePressed()
{
	VerticalInput = -1.0f;
}

void USubmarineMovementComponent::SurfacePressed()
{
	VerticalInput = 1.0f;
}

void USubmarineMovementComponent::ForwardReleased() { if (ForwardInput > 0.0f) ForwardInput = 0.0f; }
void USubmarineMovementComponent::ReverseReleased() { if (ForwardInput < 0.0f) ForwardInput = 0.0f; }
void USubmarineMovementComponent::TurnLeftReleased() { if (TurnInput < 0.0f) TurnInput = 0.0f; }
void USubmarineMovementComponent::TurnRightReleased() { if (TurnInput > 0.0f) TurnInput = 0.0f; }
void USubmarineMovementComponent::DiveReleased() { if (VerticalInput < 0.0f) VerticalInput = 0.0f; }
void USubmarineMovementComponent::SurfaceReleased() { if (VerticalInput > 0.0f) VerticalInput = 0.0f; }
