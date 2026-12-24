// Copyright Epic Games, Inc. All Rights Reserved.

#include "CommsHelmStationWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Fonts/SlateFontInfo.h"
#include "GameFramework/PlayerController.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"
#include "Styling/CoreStyle.h"
#include "SubmarineMovementComponent.h"
#include "Widgets/SBoxPanel.h"

namespace
{
	const FLinearColor ScreenBackground(0.012f, 0.022f, 0.020f, 0.98f);
	const FLinearColor PanelBackground(0.035f, 0.060f, 0.052f, 0.96f);
	const FLinearColor MutedGreen(0.39f, 0.70f, 0.48f, 1.0f);
	const FLinearColor Amber(0.88f, 0.57f, 0.24f, 1.0f);
	const FLinearColor MainText(0.76f, 0.82f, 0.72f, 1.0f);
	const FLinearColor DimText(0.39f, 0.48f, 0.41f, 1.0f);

	constexpr float HeadingStep = 5.0f;
	constexpr float DepthStep = 5.0f;
	constexpr int32 ThrottleStepPercent = 10;
	constexpr float CentimetersPerSecondToKnots = 0.0194384f;

	/** Formats a heading as three digits, showing 360 as 000. */
	FString FormatHeading(float Heading)
	{
		return FString::Printf(TEXT("%03d deg"), FMath::RoundToInt(Heading) % 360);
	}
}

void UCommsHelmStationWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);

	if (!WidgetTree)
	{
		return;
	}

	UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("StationCanvas"));
	WidgetTree->RootWidget = Canvas;
	UBorder* Screen = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ScreenFrame"));
	Screen->SetBrushColor(ScreenBackground);
	Screen->SetPadding(FMargin(54.0f));
	UCanvasPanelSlot* ScreenSlot = Canvas->AddChildToCanvas(Screen);
	ScreenSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	ScreenSlot->SetOffsets(FMargin(0.0f));

	UVerticalBox* Layout = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("StationLayout"));
	Screen->SetContent(Layout);

	UHorizontalBox* Header = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("Header"));
	Layout->AddChildToVerticalBox(Header);
	UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StationTitle"));
	Title->SetText(FText::FromString(TEXT("HADAL  //  COMMS & HELM")));
	Title->SetColorAndOpacity(FSlateColor(MainText));
	Title->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 30));
	Header->AddChildToHorizontalBox(Title);
	UTextBlock* LinkStatus = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LinkStatus"));
	LinkStatus->SetText(FText::FromString(TEXT("●  INTERNAL LINK   /   STANDBY")));
	LinkStatus->SetColorAndOpacity(FSlateColor(MutedGreen));
	LinkStatus->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16));
	UHorizontalBoxSlot* LinkSlot = Header->AddChildToHorizontalBox(LinkStatus);
	LinkSlot->SetPadding(FMargin(20.0f, 10.0f));
	LinkSlot->SetHorizontalAlignment(HAlign_Right);
	LinkSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	UTextBlock* HeaderRule = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HeaderRule"));
	HeaderRule->SetText(FText::FromString(TEXT("────────────────────────────────────────────────────────────────────────────────────────")));
	HeaderRule->SetColorAndOpacity(FSlateColor(Amber));
	HeaderRule->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16));
	Layout->AddChildToVerticalBox(HeaderRule)->SetPadding(FMargin(0.0f, 14.0f, 0.0f, 18.0f));

	UHorizontalBox* MainPanels = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("MainPanels"));
	Layout->AddChildToVerticalBox(MainPanels)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	UBorder* NavigationPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("NavigationPanel"));
	NavigationPanel->SetBrushColor(PanelBackground);
	NavigationPanel->SetPadding(FMargin(24.0f));
	UHorizontalBoxSlot* NavigationSlot = MainPanels->AddChildToHorizontalBox(NavigationPanel);
	FSlateChildSize NavigationSize(ESlateSizeRule::Fill);
	NavigationSize.Value = 1.15f;
	NavigationSlot->SetSize(NavigationSize);
	NavigationSlot->SetPadding(FMargin(0.0f, 0.0f, 12.0f, 0.0f));
	UVerticalBox* NavigationContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("NavigationContent"));
	NavigationPanel->SetContent(NavigationContent);

	UBorder* CommunicationsPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("CommunicationsPanel"));
	CommunicationsPanel->SetBrushColor(PanelBackground);
	CommunicationsPanel->SetPadding(FMargin(24.0f));
	UHorizontalBoxSlot* CommunicationsSlot = MainPanels->AddChildToHorizontalBox(CommunicationsPanel);
	FSlateChildSize CommunicationsSize(ESlateSizeRule::Fill);
	CommunicationsSize.Value = 0.85f;
	CommunicationsSlot->SetSize(CommunicationsSize);
	CommunicationsSlot->SetPadding(FMargin(12.0f, 0.0f, 0.0f, 0.0f));
	UVerticalBox* CommunicationsContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("CommunicationsContent"));
	CommunicationsPanel->SetContent(CommunicationsContent);

	auto AddLabel = [this](UVerticalBox* Parent, const TCHAR* Name, const TCHAR* Text, int32 Size, FLinearColor Color, FMargin LabelPadding = FMargin(8.0f, 6.0f)) -> UTextBlock*
	{
		UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
		Label->SetText(FText::FromString(Text));
		Label->SetColorAndOpacity(FSlateColor(Color));
		Label->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), Size));
		Parent->AddChildToVerticalBox(Label)->SetPadding(LabelPadding);
		return Label;
	};

	constexpr int32 ReadoutSize = 20;
	const FMargin ReadoutPadding(8.0f, 3.0f);
	AddLabel(NavigationContent, TEXT("NavigationHeading"), TEXT("01  /  NAVIGATION STATUS"), 20, Amber, FMargin(8.0f, 4.0f, 8.0f, 18.0f));
	DepthReadout = AddLabel(NavigationContent, TEXT("DepthReadout"), TEXT("DEPTH          ---"), ReadoutSize, MutedGreen, ReadoutPadding);
	HeadingReadout = AddLabel(NavigationContent, TEXT("HeadingReadout"), TEXT("HEADING     ---"), ReadoutSize, MainText, ReadoutPadding);
	SpeedReadout = AddLabel(NavigationContent, TEXT("SpeedReadout"), TEXT("SPEED         ---"), ReadoutSize, MainText, ReadoutPadding);
	AddLabel(NavigationContent, TEXT("TrimReadout"), TEXT("TRIM        LEVEL"), ReadoutSize, MainText, ReadoutPadding);
	AddLabel(NavigationContent, TEXT("PowerReadout"), TEXT("BUS POWER   82 %"), ReadoutSize, MutedGreen, ReadoutPadding);
	AddLabel(NavigationContent, TEXT("AutopilotHeading"), TEXT("AUTOPILOT"), 20, Amber, FMargin(8.0f, 22.0f, 8.0f, 6.0f));
	TargetHeadingReadout = AddLabel(NavigationContent, TEXT("TargetHeadingReadout"), TEXT("SET HEADING     ---"), ReadoutSize, MainText, ReadoutPadding);
	ThrottleReadout = AddLabel(NavigationContent, TEXT("ThrottleReadout"), TEXT("THROTTLE          ---"), ReadoutSize, MainText, ReadoutPadding);
	PropulsionReadout = AddLabel(NavigationContent, TEXT("PropulsionReadout"), TEXT("PROPULSION     ---"), ReadoutSize, MainText, ReadoutPadding);
	TargetDepthReadout = AddLabel(NavigationContent, TEXT("TargetDepthReadout"), TEXT("SET DEPTH        ---"), ReadoutSize, MainText, ReadoutPadding);
	DepthHoldReadout = AddLabel(NavigationContent, TEXT("DepthHoldReadout"), TEXT("DEPTH HOLD     ---"), ReadoutSize, MainText, ReadoutPadding);
	AddLabel(NavigationContent, TEXT("AutopilotKeys"), TEXT("A / D   HEADING        W / S   THROTTLE        SPACE   ENGAGE / STOP"), 14, Amber);
	AddLabel(NavigationContent, TEXT("DepthKeys"), TEXT("R / F   DEPTH            H   HOLD / RELEASE DEPTH"), 14, Amber, FMargin(8.0f, 0.0f));
	AddLabel(NavigationContent, TEXT("NavigationNote"), TEXT("POSITION DATA  /  LOCAL INSTRUMENTS ONLY"), 13, DimText, FMargin(8.0f, 22.0f, 8.0f, 4.0f));

	AddLabel(CommunicationsContent, TEXT("CommunicationsHeading"), TEXT("02  /  COMMUNICATIONS"), 20, Amber, FMargin(8.0f, 4.0f, 8.0f, 18.0f));
	AddLabel(CommunicationsContent, TEXT("ChannelReadout"), TEXT("CHANNEL  A     INTERNAL"), 18, MutedGreen);
	AddLabel(CommunicationsContent, TEXT("ReceiveReadout"), TEXT("RX   READY"), 18, MainText);
	AddLabel(CommunicationsContent, TEXT("TransmitReadout"), TEXT("TX   STANDBY"), 18, MainText);
	AddLabel(CommunicationsContent, TEXT("TrafficHeader"), TEXT("INCOMING TRAFFIC"), 14, Amber, FMargin(8.0f, 26.0f, 8.0f, 6.0f));
	AddLabel(CommunicationsContent, TEXT("TrafficPlaceholder"), TEXT("NO ACTIVE TRANSMISSIONS\n\nListening on internal circuit..."), 16, DimText);

	UTextBlock* Footer = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ExitHint"));
	Footer->SetText(FText::FromString(TEXT("ESC   /   RETURN TO CABIN")));
	Footer->SetColorAndOpacity(FSlateColor(Amber));
	Footer->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16));
	Layout->AddChildToVerticalBox(Footer)->SetPadding(FMargin(8.0f, 20.0f, 8.0f, 0.0f));
}

void UCommsHelmStationWidget::SetSubmarine(AActor* Submarine)
{
	SubmarineMovement = Submarine ? Submarine->FindComponentByClass<USubmarineMovementComponent>() : nullptr;

	// Start from the current heading and depth so engaging either one does not move the submarine unexpectedly.
	USubmarineMovementComponent* Movement = SubmarineMovement.Get();
	if (Movement && !Movement->IsPropulsionEngaged())
	{
		Movement->SetTargetHeading(FMath::RoundToFloat(Movement->GetHeading()));
	}
	if (Movement && !Movement->IsDepthHoldEngaged())
	{
		Movement->SetTargetDepth(FMath::RoundToFloat(Movement->GetDepth()));
	}
}

void UCommsHelmStationWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const USubmarineMovementComponent* Movement = SubmarineMovement.Get();
	if (!Movement || !DepthHoldReadout)
	{
		return;
	}

	const bool bEngaged = Movement->IsPropulsionEngaged();
	const bool bHoldingDepth = Movement->IsDepthHoldEngaged();
	const float SpeedKnots = Movement->GetForwardSpeed() * CentimetersPerSecondToKnots;
	const int32 ThrottlePercent = FMath::RoundToInt(Movement->GetThrottle() * 100.0f);

	DepthReadout->SetText(FText::FromString(FString::Printf(TEXT("DEPTH          %.1f m"), Movement->GetDepth())));
	HeadingReadout->SetText(FText::FromString(TEXT("HEADING     ") + FormatHeading(Movement->GetHeading())));
	SpeedReadout->SetText(FText::FromString(FString::Printf(TEXT("SPEED         %.1f kn"), SpeedKnots)));
	TargetHeadingReadout->SetText(FText::FromString(TEXT("SET HEADING     ") + FormatHeading(Movement->GetTargetHeading())));
	ThrottleReadout->SetText(FText::FromString(FString::Printf(TEXT("THROTTLE          %d %%"), ThrottlePercent)));
	PropulsionReadout->SetText(FText::FromString(bEngaged ? TEXT("PROPULSION     ENGAGED") : TEXT("PROPULSION     STOPPED")));
	PropulsionReadout->SetColorAndOpacity(FSlateColor(bEngaged ? MutedGreen : Amber));
	TargetDepthReadout->SetText(FText::FromString(FString::Printf(TEXT("SET DEPTH        %.0f m"), Movement->GetTargetDepth())));
	DepthHoldReadout->SetText(FText::FromString(bHoldingDepth ? TEXT("DEPTH HOLD     ENGAGED") : TEXT("DEPTH HOLD     OFF")));
	DepthHoldReadout->SetColorAndOpacity(FSlateColor(bHoldingDepth ? MutedGreen : Amber));
}

FReply UCommsHelmStationWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape)
	{
		CloseStation();
		return FReply::Handled();
	}

	if (USubmarineMovementComponent* Movement = SubmarineMovement.Get())
	{
		if (Key == EKeys::A || Key == EKeys::D)
		{
			const float Step = Key == EKeys::D ? HeadingStep : -HeadingStep;
			Movement->SetTargetHeading(Movement->GetTargetHeading() + Step);
			return FReply::Handled();
		}

		if (Key == EKeys::W || Key == EKeys::S)
		{
			// Step in whole percent so repeated presses always return to exactly zero.
			const int32 Step = Key == EKeys::W ? ThrottleStepPercent : -ThrottleStepPercent;
			Movement->SetThrottle((FMath::RoundToInt(Movement->GetThrottle() * 100.0f) + Step) / 100.0f);
			return FReply::Handled();
		}

		if (Key == EKeys::R || Key == EKeys::F)
		{
			const float Step = Key == EKeys::F ? DepthStep : -DepthStep;
			Movement->SetTargetDepth(Movement->GetTargetDepth() + Step);
			return FReply::Handled();
		}

		if (Key == EKeys::H)
		{
			if (!InKeyEvent.IsRepeat())
			{
				Movement->SetDepthHoldEngaged(!Movement->IsDepthHoldEngaged());
			}
			return FReply::Handled();
		}

		if (Key == EKeys::SpaceBar)
		{
			// Ignore key repeat so holding Space does not switch propulsion on and off.
			if (!InKeyEvent.IsRepeat())
			{
				Movement->SetPropulsionEngaged(!Movement->IsPropulsionEngaged());
			}
			return FReply::Handled();
		}
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UCommsHelmStationWidget::CloseStation()
{
	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->bShowMouseCursor = false;
	}

	RemoveFromParent();
}
