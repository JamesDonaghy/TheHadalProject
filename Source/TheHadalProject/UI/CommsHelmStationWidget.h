// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CommsHelmStationWidget.generated.h"

class USubmarineMovementComponent;
class UTextBlock;

/** Temporary native CRT-style Comms / Helm station interface with autopilot controls. */
UCLASS()
class THEHADALPROJECT_API UCommsHelmStationWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Connects the station to the submarine it controls. */
	void SetSubmarine(AActor* Submarine);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	void CloseStation();

	TWeakObjectPtr<USubmarineMovementComponent> SubmarineMovement;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> DepthReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> HeadingReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> SpeedReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> TargetHeadingReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> ThrottleReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> PropulsionReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> TargetDepthReadout;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> DepthHoldReadout;
};
