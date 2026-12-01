// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/UI/LobbyUISubsystem.h"

#include "Gameplay/GameMode/LobbyGameMode.h"

#include "Systems/Economy/GlobalEconomySubsystem.h"
#include "Systems/Progress/GlobalProgressSubsystem.h"
#include "Systems/Level/LevelRegistrySubsystem.h"
#include "Systems/Level/Data/LevelDefinition.h"
#include "Systems/UI/GlobalUISubsystem.h"
#include "Systems/UI/Widgets/Root/LobbyHUDRootWidget.h"
#include "Systems/UI/Widgets/Modal/LobbyUnlockConfirmWidget.h"
#include "Systems/UI/Settings/LobbyUISettings.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"


void ULobbyUISubsystem::Initialize(FSubsystemCollectionBase& Collection) {
	Super::Initialize(Collection);

	UISettings = UISettingsAsset.LoadSynchronous();
	checkf(UISettings, TEXT("DA_LobbyUISettings failed to load."));

	UE_LOG(LogTemp, Warning, TEXT("ULobbyUISubsystem::Initialize"));
}

void ULobbyUISubsystem::Deinitialize() {
	if (GlobalEconomySubsystemRef) {
		GlobalEconomySubsystemRef->OnGlobalEconomyChanged.RemoveDynamic(this, &ULobbyUISubsystem::HandleGlobalEconomyChanged);
	}	

	Super::Deinitialize();
}

TSubclassOf<AGameModeBase> ULobbyUISubsystem::GetRequiredGameModeClass() const {
	return ALobbyGameMode::StaticClass();
}

void ULobbyUISubsystem::InitializeHUD() {
	UGameInstance* GI = GetWorld()->GetGameInstance();

	auto* GlobalUI = GI->GetSubsystem<UGlobalUISubsystem>();
	checkf(GlobalUI, TEXT("ULobbyUISubsystem::InitializeHUD / GlobalUI is not loaded"));

	GlobalEconomySubsystemRef = GI->GetSubsystem<UGlobalEconomySubsystem>();
	checkf(GlobalEconomySubsystemRef, TEXT("ULobbyUISubsystem::InitializeHUD / GlobalEconomySubsystemRef is not loaded"));
	
	GlobalProgressSubsystemRef = GI->GetSubsystem<UGlobalProgressSubsystem>();
	checkf(GlobalProgressSubsystemRef, TEXT("ULobbyUISubsystem::InitializeHUD / GlobalProgressSubsystemRef is not loaded"));

	LevelRegistrySubsystemRef = GI->GetSubsystem<ULevelRegistrySubsystem>();
	checkf(LevelRegistrySubsystemRef, TEXT("ULobbyUISubsystem::InitializeHUD / LevelRegistrySubsystemRef is not loaded"));

	LobbyRoot = CastChecked<ULobbyHUDRootWidget>(GlobalUI->GetCurrentRootWidget());
	LobbyRoot->SetGlobalCurrency(GlobalEconomySubsystemRef->GetSnapshot().GlobalCurrency);
	GlobalEconomySubsystemRef->OnGlobalEconomyChanged.AddDynamic(this, &ULobbyUISubsystem::HandleGlobalEconomyChanged);
}

void ULobbyUISubsystem::HandleGlobalEconomyChanged(const FGlobalEconomySnapshot& Snapshot) {
	LobbyRoot->SetGlobalCurrency(Snapshot.GlobalCurrency);
}

void ULobbyUISubsystem::ShowUnlockConfirm(const FGameplayTag& LevelTag) {
	const ULevelDefinition* Definition = LevelRegistrySubsystemRef->FindLevelDefinition(LevelTag);
	if (!Definition) {
		UE_LOG(LogTemp, Warning, TEXT("ULobbyUISubsystem::ShowUnlockConfirm / %s is not registered in LevelRegistry"), *LevelTag.ToString());
		return;
	}

	if (!UnlockConfirmWidget) {
		UnlockConfirmWidget = CreateWidget<ULobbyUnlockConfirmWidget>(GetWorld()->GetFirstPlayerController(), UISettings->UnlockConfirmWidgetClass);
		UnlockConfirmWidget->OnConfirmed.AddDynamic(this, &ULobbyUISubsystem::HandleUnlockConfirmed);
		UnlockConfirmWidget->OnCancelled.AddDynamic(this, &ULobbyUISubsystem::HandleUnlockCancelled);
	}

	PendingUnlockLevel = LevelTag;
	UnlockConfirmWidget->SetUnlockInfo(Definition->LevelDisplayName, Definition->UnlockPrice, GlobalEconomySubsystemRef->GetSnapshot().GlobalCurrency);
	LobbyRoot->ShowModal(UnlockConfirmWidget);
}

void ULobbyUISubsystem::HandleUnlockConfirmed() {
	GlobalProgressSubsystemRef->TryUnlockLevel(PendingUnlockLevel);
	LobbyRoot->ClearModal();
}

void ULobbyUISubsystem::HandleUnlockCancelled() {
	LobbyRoot->ClearModal();
}