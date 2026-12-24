// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SonarStationWidget.generated.h"

/** Full-screen sonar display with range rings, a rotating sweep and nearby contacts. */
UCLASS()
class THEHADALPROJECT_API USonarStationWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Sets the submarine at the centre of the display and finds the contacts in its level. */
	void SetSubmarine(AActor* InSubmarine);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	void CloseStation();

	TWeakObjectPtr<AActor> Submarine;

	/** Actors tagged "SonarContact" when the station was opened. */
	TArray<TWeakObjectPtr<AActor>> Contacts;

	/** Current sweep bearing in degrees, clockwise from the bow. */
	float SweepAngle = 0.0f;
};
