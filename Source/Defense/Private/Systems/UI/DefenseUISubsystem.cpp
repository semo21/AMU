// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/UI/DefenseUISubsystem.h"

#include "Systems/Economy/DefenseEconomySubsystem.h"
#include "Systems/UI/GlobalUISubsystem.h"
#include "Systems/UI/Widgets/Root/DefenseHUDRootWidget.h"
#include "Systems/UI/Settings/DefenseUISettings.h"
#include "Systems/UI/Widgets/Result/DefenseResultWidget.h"
#include "Gameplay/GameMode/DefenseGameMode.h"

#include "Engine/GameInstance.h"



void UDefenseUISubsystem::Initialize(FSubsystemCollectionBase& Collection) {
	Super::Initialize(Collection);

	UISettings = UISettingsAsset.LoadSynchronous();
	UE_LOG(LogTemp, Log, TEXT("UDefenseUISubsystem::Initialize / UISettings: %s"), UISettings ? TEXT("Loaded") : TEXT("Null"));
}

void UDefenseUISubsystem::Deinitialize() {
	if (DefenseEconomyRef) {
		DefenseEconomyRef->OnDefenseEconomyChanged.RemoveDynamic(this, &UDefenseUISubsystem::HandleDefenseEconomyChanged);
	}
	
	Super::Deinitialize();
}

void UDefenseUISubsystem::InitializeHUD() {
	UGameInstance* GI = GetWorld()->GetGameInstance();

	auto* GlobalUI = GI->GetSubsystem<UGlobalUISubsystem>();
	checkf(GlobalUI, TEXT("UDefenseUISubsystem::InitializeHUD / GlobalUI is not loaded"));

	DefenseEconomyRef = GetWorld()->GetSubsystem<UDefenseEconomySubsystem>();
	checkf(DefenseEconomyRef, TEXT("UDefenseUISubsystem::InitializeHUD / DefenseEconomyRef is not loaded"));

	DefenseRoot = CastChecked<UDefenseHUDRootWidget>(GlobalUI->GetCurrentRootWidget());
	DefenseRoot->SetCurrency(DefenseEconomyRef->GetSnapshot().Currency);
	DefenseEconomyRef->OnDefenseEconomyChanged.AddDynamic(this, &UDefenseUISubsystem::HandleDefenseEconomyChanged);
}

void UDefenseUISubsystem::HandleDefenseEconomyChanged(const FDefenseEconomySnapshot& Snapshot) {
	DefenseRoot->SetCurrency(Snapshot.Currency);
}

void UDefenseUISubsystem::ShowResult(APlayerController* PC, EDefenseMatchState Result) {
	if (!PC || !UISettings || !UISettings->ResultWidgetClass) return;

	if (!ResultWidget) {
		ResultWidget = CreateWidget<UDefenseResultWidget>(PC, UISettings->ResultWidgetClass);
	}
	if (!ResultWidget) return;

	ResultWidget->SetResult(Result);
	if (!ResultWidget->IsInViewport()) {
		ResultWidget->AddToViewport(10);
	}
}

TSubclassOf<AGameModeBase> UDefenseUISubsystem::GetRequiredGameModeClass() const {
	return ADefenseGameMode::StaticClass();
}