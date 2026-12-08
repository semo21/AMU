// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Economy/DefenseEconomySubsystem.h"

#include "Gameplay/GameMode/DefenseGameMode.h"
#include "Systems/Economy/Settings/DefenseEconomySettings.h"
#include "Gameplay/Actors/Defense/DefenseEnemyBase.h"


void UDefenseEconomySubsystem::Initialize(FSubsystemCollectionBase& Collection) {
	Super::Initialize(Collection);
	
	DefenseEconomySettings = DefenseEconomySettingsAsset.LoadSynchronous();
	checkf(DefenseEconomySettings, TEXT("UDefenseEconomySubsystem::Initialize / DefenseEconomySettings is not loaded"));

	DefenseEconomySnapshot.Currency = DefenseEconomySettings->StartingCurrency;
}

TSubclassOf<AGameModeBase> UDefenseEconomySubsystem::GetRequiredGameModeClass() const {
	return ADefenseGameMode::StaticClass();
}

double UDefenseEconomySubsystem::CalculateSettlementReward(EDefenseMatchState Result) const {
	switch (Result) {
	case EDefenseMatchState::Victory:
		return DefenseEconomySettings->VictoryReward;
	case EDefenseMatchState::Defeat:
		return DefenseEconomySettings->DefeatReward;
	default:
		return 0.0;
	}
}

void UDefenseEconomySubsystem::AddCurrency(double Amount) {
	DefenseEconomySnapshot.Currency += Amount;
	OnDefenseEconomyChanged.Broadcast(DefenseEconomySnapshot);
}

bool UDefenseEconomySubsystem::TrySpendCurrency(double Amount) {
	if (DefenseEconomySnapshot.Currency < Amount) {
		UE_LOG(LogTemp, Warning, TEXT("UDefenseEconomySubsystem::TrySpendCurrency / Need more currency"));
		return false;
	}
	DefenseEconomySnapshot.Currency -= Amount;
	OnDefenseEconomyChanged.Broadcast(DefenseEconomySnapshot);
	return true;
}

void UDefenseEconomySubsystem::GrantKillReward(const ADefenseEnemyBase* Enemy) {	
	AddCurrency(Enemy->GetKillReward());
}

void UDefenseEconomySubsystem::GrantWaveClearReward() {
	AddCurrency(DefenseEconomySettings->WaveClearReward);
}