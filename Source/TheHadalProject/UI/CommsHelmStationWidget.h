// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CommsHelmStationWidget.generated.h"

/** Temporary native CRT-style Comms / Helm station interface. */
UCLASS()
class THEHADALPROJECT_API UCommsHelmStationWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	void CloseStation();
};
