// Copyright Epic Games, Inc. All Rights Reserved.

#include "SonarStationWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Fonts/SlateFontInfo.h"
#include "GameFramework/PlayerController.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

namespace
{
	const FLinearColor SonarBackground(0.012f, 0.022f, 0.020f, 0.98f);
	const FLinearColor SonarGreen(0.39f, 0.70f, 0.48f, 1.0f);
	const FLinearColor SonarRing(0.16f, 0.30f, 0.21f, 1.0f);
	const FLinearColor SonarAmber(0.88f, 0.57f, 0.24f, 1.0f);
	const FLinearColor SonarText(0.76f, 0.82f, 0.72f, 1.0f);

	const FName SonarContactTag(TEXT("SonarContact"));

	/** Distance from the submarine to the outer ring, in metres. */
	constexpr float SonarRangeMeters = 100.0f;
	constexpr float SweepDegreesPerSecond = 60.0f;
	constexpr int32 RingCount = 4;
	constexpr int32 RingSegments = 64;

	/** Converts a bearing, clockwise from the top of the display, to a screen direction. */
	FVector2D BearingToScreen(float Degrees)
	{
		const float Radians = FMath::DegreesToRadians(Degrees);
		return FVector2D(FMath::Sin(Radians), -FMath::Cos(Radians));
	}
}

void USonarStationWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);

	if (!WidgetTree)
	{
		return;
	}

	UBorder* Screen = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ScreenFrame"));
	Screen->SetBrushColor(SonarBackground);
	Screen->SetPadding(FMargin(54.0f));
	WidgetTree->RootWidget = Screen;

	UVerticalBox* Layout = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("StationLayout"));
	Screen->SetContent(Layout);

	UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StationTitle"));
	Title->SetText(FText::FromString(TEXT("HADAL  //  SONAR")));
	Title->SetColorAndOpacity(FSlateColor(SonarText));
	Title->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 30));
	// Fill the remaining height so the exit hint sits at the bottom of the screen.
	Layout->AddChildToVerticalBox(Title)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	UTextBlock* Footer = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ExitHint"));
	Footer->SetText(FText::FromString(TEXT("ESC   /   RETURN TO CABIN")));
	Footer->SetColorAndOpacity(FSlateColor(SonarAmber));
	Footer->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16));
	Layout->AddChildToVerticalBox(Footer);
}

void USonarStationWidget::SetSubmarine(AActor* InSubmarine)
{
	Submarine = InSubmarine;

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsWithTag(this, SonarContactTag, FoundActors);

	Contacts.Reset();
	for (AActor* FoundActor : FoundActors)
	{
		Contacts.Add(FoundActor);
	}
}

void USonarStationWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	SweepAngle = FMath::Fmod(SweepAngle + SweepDegreesPerSecond * InDeltaTime, 360.0f);
}

int32 USonarStationWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const int32 DisplayLayer = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled) + 1;

	const FVector2D Size(AllottedGeometry.GetLocalSize());
	const FVector2D Center = Size * 0.5f;
	const float Radius = FMath::Min(Size.X, Size.Y) * 0.36f;
	const FPaintGeometry PaintGeometry = AllottedGeometry.ToPaintGeometry();

	auto DrawLine = [&](const FVector2D& Start, const FVector2D& End, const FLinearColor& Color, float Thickness)
	{
		const TArray<FVector2D> Points = { Start, End };
		FSlateDrawElement::MakeLines(OutDrawElements, DisplayLayer, PaintGeometry, Points, ESlateDrawEffect::None, Color, true, Thickness);
	};

	auto DrawLabel = [&](const FVector2D& Position, const FString& Text, int32 FontSize, const FLinearColor& Color)
	{
		FSlateDrawElement::MakeText(OutDrawElements, DisplayLayer,
			AllottedGeometry.ToPaintGeometry(FVector2f(80.0f, 24.0f), FSlateLayoutTransform(FVector2f(Position))),
			Text, FSlateFontInfo(FCoreStyle::GetDefaultFont(), FontSize), ESlateDrawEffect::None, Color);
	};

	// Range rings
	for (int32 Ring = 1; Ring <= RingCount; ++Ring)
	{
		const float RingRadius = Radius * Ring / RingCount;
		TArray<FVector2D> Points;
		Points.Reserve(RingSegments + 1);
		for (int32 Segment = 0; Segment <= RingSegments; ++Segment)
		{
			Points.Add(Center + BearingToScreen(360.0f * Segment / RingSegments) * RingRadius);
		}
		FSlateDrawElement::MakeLines(OutDrawElements, DisplayLayer, PaintGeometry, Points, ESlateDrawEffect::None, SonarRing, true, 1.5f);

		const int32 RingMeters = FMath::RoundToInt(SonarRangeMeters * Ring / RingCount);
		DrawLabel(Center + FVector2D(RingRadius + 6.0f, 4.0f), FString::Printf(TEXT("%d m"), RingMeters), 11, SonarGreen);
	}

	// Fore/aft and port/starboard lines
	DrawLine(Center - FVector2D(Radius, 0.0f), Center + FVector2D(Radius, 0.0f), SonarRing, 1.0f);
	DrawLine(Center - FVector2D(0.0f, Radius), Center + FVector2D(0.0f, Radius), SonarRing, 1.0f);

	// Bow marker: the top of the display is always the submarine's bow
	const FVector2D BowPoint = Center - FVector2D(0.0f, Radius);
	DrawLine(BowPoint - FVector2D(0.0f, 12.0f), BowPoint + FVector2D(0.0f, 12.0f), SonarAmber, 3.0f);
	DrawLabel(BowPoint + FVector2D(12.0f, -30.0f), TEXT("BOW"), 14, SonarAmber);

	// Sweep line with a short fading trail behind it
	constexpr int32 TrailLines = 20;
	for (int32 Index = TrailLines; Index >= 0; --Index)
	{
		FLinearColor Color = SonarGreen;
		Color.A = Index == 0 ? 1.0f : 0.35f * (1.0f - static_cast<float>(Index) / TrailLines);
		DrawLine(Center, Center + BearingToScreen(SweepAngle - Index * 1.5f) * Radius, Color, Index == 0 ? 2.5f : 4.0f);
	}

	// Contacts, placed by their horizontal direction and distance from the submarine
	const AActor* SubmarineActor = Submarine.Get();
	if (!SubmarineActor)
	{
		return DisplayLayer;
	}

	// The submarine model is built with its bow along +Y, which puts starboard along -X.
	const FVector BowDirection = SubmarineActor->GetActorRightVector();
	const FVector StarboardDirection = -SubmarineActor->GetActorForwardVector();
	constexpr float CentimetersPerMeter = 100.0f;
	const FVector2D MarkerSize(12.0f, 12.0f);

	for (const TWeakObjectPtr<AActor>& Contact : Contacts)
	{
		if (!Contact.IsValid())
		{
			continue;
		}

		const FVector Offset = (Contact->GetActorLocation() - SubmarineActor->GetActorLocation()) / CentimetersPerMeter;
		const FVector2D DisplayOffset(FVector::DotProduct(Offset, StarboardDirection), -FVector::DotProduct(Offset, BowDirection));
		if (DisplayOffset.Size() > SonarRangeMeters)
		{
			continue;
		}

		const FVector2D MarkerPosition = Center + DisplayOffset * (Radius / SonarRangeMeters) - MarkerSize * 0.5f;
		FSlateDrawElement::MakeBox(OutDrawElements, DisplayLayer + 1,
			AllottedGeometry.ToPaintGeometry(FVector2f(MarkerSize), FSlateLayoutTransform(FVector2f(MarkerPosition))),
			FCoreStyle::Get().GetBrush("WhiteBrush"), ESlateDrawEffect::None, SonarAmber);
	}

	return DisplayLayer + 1;
}

FReply USonarStationWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		CloseStation();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void USonarStationWidget::CloseStation()
{
	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->bShowMouseCursor = false;
	}

	RemoveFromParent();
}
