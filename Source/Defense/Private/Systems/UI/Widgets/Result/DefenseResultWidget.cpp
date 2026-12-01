// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/UI/Widgets/Result/DefenseResultWidget.h"

#include "Systems/Level/LevelTravelSubsystem.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "NativeGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Level_Lobby, "Level.Lobby");

void UDefenseResultWidget::NativeOnInitialized() {
	Super::NativeOnInitialized();

	if (Btn_Lobby) {
		Btn_Lobby->OnClicked.AddDynamic(this, &UDefenseResultWidget::HandleLobbyButtonClicked);
	}
}

void UDefenseResultWidget::HandleLobbyButtonClicked() {
	GetGameInstance()
		->GetSubsystem<ULevelTravelSubsystem>()
		->TravelToLevel(TAG_Level_Lobby);
}

void UDefenseResultWidget::SetResult(EDefenseMatchState Result) {
	if (!Txt_Result) return;

	switch (Result) {
	case EDefenseMatchState::Victory:
		Txt_Result->SetText(FText::FromString(TEXT("Victory")));
		break;
	case EDefenseMatchState::Defeat:
		Txt_Result->SetText(FText::FromString(TEXT("Defeat")));
		break;
	default:
		break;
	}
}