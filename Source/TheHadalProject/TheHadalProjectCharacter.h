// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "TheHadalProjectCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UPrimitiveComponent;
class UUserWidget;
class USubmarineMovementComponent;
class AActor;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class ATheHadalProjectCharacter : public ACharacter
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

	/** Enhanced Input action used for interacting with the actor under the camera trace. */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* InteractAction;

	/** Maximum interaction trace distance in centimetres. */
	UPROPERTY(EditAnywhere, Category="Interaction", meta=(ClampMin="0.0"))
	float InteractionTraceDistance = 300.0f;

	/** Camera height above the base of the pilot's chair while seated, in centimetres. */
	UPROPERTY(EditAnywhere, Category="Pilot Chair", meta=(ClampMin="0.0"))
	float SeatedEyeHeight = 175.0f;
	
public:
	ATheHadalProjectCharacter();
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;

protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);
	void InteractInput();
	void UpdateInteractionTarget();
	void ClearInteractionTarget();

	/** Opens a full-screen station interface and gives it keyboard focus. */
	void OpenStation(TSubclassOf<UUserWidget> StationClass);

	/** Seats the player in the chair, facing the bow. */
	void SitInChair(UPrimitiveComponent* Chair);

	/** Returns the player to where they were standing in the submarine before they sat down. */
	void StandUp();

	/** Turns the seated player's view with the submarine. */
	void UpdateSeatedView();

	/** Passes the steering keys to the submarine while seated: W/S throttle, A/D turn, R/F surface and dive. */
	void UpdateManualSteering();

	/** Blueprint hook for showing the prompt returned by an interactable. */
	UFUNCTION(BlueprintImplementableEvent, Category="Interaction")
	void ShowInteractionPrompt(const FText& Prompt);

	/** Blueprint hook for hiding the interaction prompt. */
	UFUNCTION(BlueprintImplementableEvent, Category="Interaction")
	void HideInteractionPrompt();

	UPROPERTY(Transient)
	TObjectPtr<AActor> CurrentInteractableActor;

	UPROPERTY(Transient)
	TObjectPtr<UPrimitiveComponent> CurrentInteractableComponent;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> ActiveStationWidget;

	/** Chair the player is sitting in, or null while standing. */
	UPROPERTY(Transient)
	TObjectPtr<UPrimitiveComponent> SeatedChair;

	/** Submarine the player is steering from the chair, or null while standing. */
	UPROPERTY(Transient)
	TObjectPtr<USubmarineMovementComponent> PilotedSubmarine;

	/** Standing position before sitting down, relative to the submarine. */
	FVector StandingLocation = FVector::ZeroVector;

	/** Submarine yaw when the seated view was last updated. */
	float LastSubmarineYaw = 0.0f;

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

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};

