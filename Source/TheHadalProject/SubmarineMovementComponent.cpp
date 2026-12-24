// Copyright Epic Games, Inc. All Rights Reserved.

#include "SubmarineMovementComponent.h"

#include "Components/ChildActorComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "InputCoreTypes.h"

namespace
{
	constexpr float MetersToCentimeters = 100.0f;

	/** Planning for less than the full braking power avoids overshooting the target. */
	constexpr float BrakingMargin = 0.8f;

	/** Returns the rate that closes the remaining error, slowing down early enough to stop on the target. */
	float GetApproachRate(float Error, float MaxRate, float Acceleration, float DeltaTime)
	{
		const float Remaining = FMath::Abs(Error);
		const float BrakingRate = FMath::Sqrt(2.0f * Acceleration * BrakingMargin * Remaining);
		return FMath::Sign(Error) * FMath::Min3(MaxRate, BrakingRate, Remaining / DeltaTime);
	}

	/** Returns how far the submarine still travels while easing to a stop, matching GetApproachRate. */
	float GetStoppingDistance(float Rate, float Acceleration)
	{
		return Rate * FMath::Abs(Rate) / (2.0f * Acceleration * BrakingMargin);
	}
}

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

	if (const AActor* Submarine = GetOwner())
	{
		StartingHeight = Submarine->GetActorLocation().Z;
	}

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

	AActor* Owner = GetOwner();
	if (!Owner || DeltaTime <= 0.0f)
	{
		return;
	}

	if (bManualControl)
	{
		UpdateManualThrottle(DeltaTime);
	}

	// Propulsion replaces the forward and turn input while it is engaged, except when turning by hand.
	float DesiredForwardSpeed = ForwardInput * ForwardSpeed;
	float DesiredTurnRate = TurnInput * TurnRate;
	if (bPropulsionEngaged)
	{
		DesiredForwardSpeed = FMath::Clamp(Throttle, -1.0f, 1.0f) * ForwardSpeed;

		if (!bManualControl || TurnInput == 0.0f)
		{
			// Turn the shorter way round to the target heading.
			const float HeadingError = FMath::FindDeltaAngleDegrees(GetHeading(), TargetHeading);
			DesiredTurnRate = GetApproachRate(HeadingError, TurnRate, TurnAcceleration, DeltaTime);
		}
	}

	// Depth hold replaces the vertical input while it is engaged, except when diving or surfacing by hand.
	float DesiredVerticalSpeed = VerticalInput * VerticalSpeed;
	if (bManualControl && VerticalInput != 0.0f)
	{
		// Level off at the surface instead of climbing out of the water.
		const float SurfaceRate = GetApproachRate(GetDepth() * MetersToCentimeters, VerticalSpeed, VerticalAcceleration, DeltaTime);
		DesiredVerticalSpeed = FMath::Min(DesiredVerticalSpeed, SurfaceRate);
	}
	else if (bDepthHoldEngaged)
	{
		// Depth increases downwards, so being too deep means moving up.
		const float HeightError = (GetDepth() - TargetDepth) * MetersToCentimeters;
		DesiredVerticalSpeed = GetApproachRate(HeightError, VerticalSpeed, VerticalAcceleration, DeltaTime);
	}

	CurrentForwardSpeed = FMath::FInterpConstantTo(CurrentForwardSpeed, DesiredForwardSpeed, DeltaTime, ForwardAcceleration);
	CurrentTurnRate = FMath::FInterpConstantTo(CurrentTurnRate, DesiredTurnRate, DeltaTime, TurnAcceleration);
	CurrentVerticalSpeed = FMath::FInterpConstantTo(CurrentVerticalSpeed, DesiredVerticalSpeed, DeltaTime, VerticalAcceleration);

	if (FMath::IsNearlyZero(CurrentForwardSpeed) && FMath::IsNearlyZero(CurrentTurnRate) && FMath::IsNearlyZero(CurrentVerticalSpeed))
	{
		return;
	}

	const FVector CurrentLocation = Owner->GetActorLocation();
	const FRotator CurrentRotation = Owner->GetActorRotation();
	// The submarine model is built with its bow along the actor's +Y axis.
	const FVector ForwardDelta = Owner->GetActorRightVector() * (CurrentForwardSpeed * DeltaTime);
	const FVector VerticalDelta = FVector::UpVector * (CurrentVerticalSpeed * DeltaTime);
	const FVector TargetLocation = CurrentLocation + ForwardDelta + VerticalDelta;
	const FRotator TargetRotation = CurrentRotation + FRotator(0.0f, CurrentTurnRate * DeltaTime, 0.0f);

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
	else
	{
		CurrentForwardSpeed = 0.0f;
		CurrentTurnRate = 0.0f;
		CurrentVerticalSpeed = 0.0f;
	}
}

void USubmarineMovementComponent::SetMovementInput(float Forward, float Turn, float Vertical)
{
	const bool bTurnReleased = TurnInput != 0.0f && Turn == 0.0f;
	const bool bVerticalReleased = VerticalInput != 0.0f && Vertical == 0.0f;

	ForwardInput = FMath::Clamp(Forward, -1.0f, 1.0f);
	TurnInput = FMath::Clamp(Turn, -1.0f, 1.0f);
	VerticalInput = FMath::Clamp(Vertical, -1.0f, 1.0f);

	if (bManualControl && bTurnReleased)
	{
		HoldCurrentHeading();
	}
	if (bManualControl && bVerticalReleased)
	{
		HoldCurrentDepth();
	}
}

void USubmarineMovementComponent::SetManualControl(bool bEnabled)
{
	bManualControl = bEnabled;
	bThrottleStoppedAtZero = false;
	SetMovementInput(0.0f, 0.0f, 0.0f);

	SetThrottle(ForwardSpeed > 0.0f ? CurrentForwardSpeed / ForwardSpeed : 0.0f);
	HoldCurrentHeading();
	HoldCurrentDepth();
	bPropulsionEngaged = true;
	bDepthHoldEngaged = true;
}

void USubmarineMovementComponent::UpdateManualThrottle(float DeltaTime)
{
	if (ForwardInput == 0.0f)
	{
		bThrottleStoppedAtZero = false;
		return;
	}
	if (bThrottleStoppedAtZero)
	{
		return;
	}

	const float NewThrottle = Throttle + ForwardInput * ManualThrottleRate * DeltaTime;
	if (Throttle != 0.0f && NewThrottle * Throttle <= 0.0f)
	{
		// Pause at zero so the submarine can be stopped without looking at the Helm.
		Throttle = 0.0f;
		bThrottleStoppedAtZero = true;
		return;
	}
	SetThrottle(NewThrottle);
}

void USubmarineMovementComponent::HoldCurrentHeading()
{
	SetTargetHeading(GetHeading() + GetStoppingDistance(CurrentTurnRate, TurnAcceleration));
}

void USubmarineMovementComponent::HoldCurrentDepth()
{
	// Moving up reduces depth.
	SetTargetDepth(GetDepth() - GetStoppingDistance(CurrentVerticalSpeed, VerticalAcceleration) / MetersToCentimeters);
}

void USubmarineMovementComponent::StopMovement()
{
	bPropulsionEngaged = false;
	bDepthHoldEngaged = false;
	SetMovementInput(0.0f, 0.0f, 0.0f);
}

float USubmarineMovementComponent::GetHeading() const
{
	// The bow points along the actor's +Y axis, 90 degrees clockwise from its yaw.
	const AActor* Owner = GetOwner();
	return Owner ? FRotator::ClampAxis(Owner->GetActorRotation().Yaw + 90.0f) : 0.0f;
}

float USubmarineMovementComponent::GetDepth() const
{
	const AActor* Owner = GetOwner();
	return Owner ? StartingDepth + (StartingHeight - Owner->GetActorLocation().Z) / MetersToCentimeters : 0.0f;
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
