// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "SubmarineMovementComponent.generated.h"

/** Simple collision-aware movement and temporary test controls for a submarine actor. */
UCLASS(ClassGroup=(Submarine), meta=(BlueprintSpawnableComponent))
class THEHADALPROJECT_API USubmarineMovementComponent : public UBoxComponent
{
	GENERATED_BODY()

public:
	USubmarineMovementComponent();

	virtual void OnRegister() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Set normalized movement values from -1 to 1. This is the interface future Helm controls can call. */
	UFUNCTION(BlueprintCallable, Category="Submarine Movement")
	void SetMovementInput(float Forward, float Turn, float Vertical);

	UFUNCTION(BlueprintCallable, Category="Submarine Movement")
	void StopMovement();

	/**
	 * Switches between steering by hand with SetMovementInput and the autopilot.
	 * Either way the submarine carries on at its current speed, heading and depth.
	 */
	void SetManualControl(bool bEnabled);

	/** Direction the bow is pointing, in degrees from 0 to 360, increasing clockwise. */
	UFUNCTION(BlueprintPure, Category="Submarine Movement")
	float GetHeading() const;

	/** Actual forward speed in cm/s, negative in reverse. */
	float GetForwardSpeed() const { return CurrentForwardSpeed; }

	bool IsPropulsionEngaged() const { return bPropulsionEngaged; }
	void SetPropulsionEngaged(bool bEngaged) { bPropulsionEngaged = bEngaged; }

	float GetTargetHeading() const { return TargetHeading; }
	void SetTargetHeading(float Heading) { TargetHeading = FRotator::ClampAxis(Heading); }

	float GetThrottle() const { return Throttle; }
	void SetThrottle(float NewThrottle) { Throttle = FMath::Clamp(NewThrottle, -1.0f, 1.0f); }

	/** Current depth in metres, increasing downwards. */
	UFUNCTION(BlueprintPure, Category="Submarine Movement")
	float GetDepth() const;

	bool IsDepthHoldEngaged() const { return bDepthHoldEngaged; }
	void SetDepthHoldEngaged(bool bEngaged) { bDepthHoldEngaged = bEngaged; }

	float GetTargetDepth() const { return TargetDepth; }
	void SetTargetDepth(float Depth) { TargetDepth = FMath::Max(Depth, 0.0f); }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="0.0"))
	float ForwardSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="0.0"))
	float TurnRate = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="0.0"))
	float VerticalSpeed = 200.0f;

	/** How quickly forward speed builds up and falls away, in cm/s per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="1.0"))
	float ForwardAcceleration = 50.0f;

	/** How quickly turning builds up and falls away, in degrees/s per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="1.0"))
	float TurnAcceleration = 10.0f;

	/** How quickly dive and surface speed builds up and falls away, in cm/s per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="1.0"))
	float VerticalAcceleration = 50.0f;

	/** How quickly holding forward or reverse moves the throttle under manual control, as a fraction per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="0.01"))
	float ManualThrottleRate = 0.25f;

	/** Depth in metres at the submarine's starting position, until the world has a real sea level. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement", meta=(ClampMin="0.0"))
	float StartingDepth = 100.0f;

	/** Actual forward speed in cm/s, negative in reverse. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category="Submarine Movement")
	float CurrentForwardSpeed = 0.0f;

	/** Actual turn rate in degrees/s, positive to starboard. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category="Submarine Movement")
	float CurrentTurnRate = 0.0f;

	/** Actual vertical speed in cm/s, positive when surfacing. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category="Submarine Movement")
	float CurrentVerticalSpeed = 0.0f;

	/** While engaged, the submarine turns to TargetHeading and keeps moving at Throttle without any held input. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Helm")
	bool bPropulsionEngaged = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Helm", meta=(ClampMin="0.0", ClampMax="360.0"))
	float TargetHeading = 0.0f;

	/** Fraction of ForwardSpeed, from -1 (full reverse) to 1 (full ahead). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Helm", meta=(ClampMin="-1.0", ClampMax="1.0"))
	float Throttle = 0.0f;

	/** While engaged, the submarine dives or surfaces to TargetDepth and stays there. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Helm")
	bool bDepthHoldEngaged = false;

	/** Depth to hold, in metres. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Helm", meta=(ClampMin="0.0"))
	float TargetDepth = 0.0f;

	/** Arrow keys move and turn; Page Up/Down dive and surface while the test controls are enabled. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Submarine Movement|Testing")
	bool bEnableTemporaryTestControls = false;

private:
	/** World height that corresponds to StartingDepth. */
	double StartingHeight = 0.0;

	float ForwardInput = 0.0f;
	float TurnInput = 0.0f;
	float VerticalInput = 0.0f;

	/** While steering by hand, forward input moves the throttle and turn and vertical input override the autopilot. */
	bool bManualControl = false;

	/** Set when the throttle reaches zero, so the key must be pressed again to go past it. */
	bool bThrottleStoppedAtZero = false;

	void UpdateManualThrottle(float DeltaTime);

	/** Targets the heading the submarine will reach once its current turn has eased out. */
	void HoldCurrentHeading();

	/** Targets the depth the submarine will reach once its current dive or climb has eased out. */
	void HoldCurrentDepth();

	void ForwardPressed();
	void ReversePressed();
	void TurnLeftPressed();
	void TurnRightPressed();
	void DivePressed();
	void SurfacePressed();
	void ForwardReleased();
	void ReverseReleased();
	void TurnLeftReleased();
	void TurnRightReleased();
	void DiveReleased();
	void SurfaceReleased();
};
