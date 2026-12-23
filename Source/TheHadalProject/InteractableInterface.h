// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

class AActor;
class UPrimitiveComponent;

UINTERFACE(BlueprintType)
class THEHADALPROJECT_API UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/** Implement on actors that can be used by the first-person interaction trace. */
class THEHADALPROJECT_API IInteractableInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	FText GetInteractionPrompt(UPrimitiveComponent* HitComponent) const;
	virtual FText GetInteractionPrompt_Implementation(UPrimitiveComponent* HitComponent) const { return FText::GetEmpty(); }

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent);
	virtual void Interact_Implementation(AActor* Interactor, UPrimitiveComponent* HitComponent) {}
};
