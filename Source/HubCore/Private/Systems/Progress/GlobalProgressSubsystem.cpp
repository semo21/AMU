// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Progress/GlobalProgressSubsystem.h"
#include "Systems/Save/SaveManagerSubsystem.h"
#include "Systems/Economy/GlobalEconomySubsystem.h"
#include "Systems/Progress/Settings/GlobalProgressSettings.h"
#include "Systems/Level/LevelRegistrySubsystem.h"
#include "Systems/Level/Data/LevelDefinition.h"

void UGlobalProgressSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	GlobalProgressSettings = GlobalProgressSettingsAsset.LoadSynchronous();
	checkf(GlobalProgressSettings, TEXT("UGlobalProgressSubsystem::Initialize / DA_GlobalProgressSettings is not loaded"));

	SaveManagerRef = Collection.InitializeDependency<USaveManagerSubsystem>();
	checkf(SaveManagerRef, TEXT("UGlobalProgressSubsystem::Initialize / SaveManagerRef is not loaded"));

	GlobalEconomyRef = Collection.InitializeDependency<UGlobalEconomySubsystem>();
	checkf(GlobalEconomyRef,TEXT("UGlobalProgressSubsystem::Initialize / GlobalEconomyRef is not loaded"));
	
	LevelRegistryRef = Collection.InitializeDependency<ULevelRegistrySubsystem>();
	checkf(LevelRegistryRef, TEXT("UGlobalProgressSubsystem::Initialize / LevelRegistryRef is not loaded"));

	SaveManagerRef->LoadProgress(GlobalProgressSnapshot);

	GlobalProgressSnapshot.UnlockedLevels.AppendTags(GlobalProgressSettings->InitialUnlockedLevel);
}

void UGlobalProgressSubsystem::Deinitialize()
{
	SaveManagerRef->SaveProgress(GlobalProgressSnapshot);
	Super::Deinitialize();
}

bool UGlobalProgressSubsystem::IsLevelUnlocked(const FGameplayTag& LevelTag) const
{
	return GlobalProgressSnapshot.UnlockedLevels.HasTag(LevelTag);
}

bool UGlobalProgressSubsystem::TryUnlockLevel(const FGameplayTag& LevelTag) {
	if (IsLevelUnlocked(LevelTag)) {
		UE_LOG(LogTemp, Warning, TEXT("UGlobalProgressSubsystem::TryUnlockLevel / %s Level is already unlocked"), *LevelTag.ToString());
		return false;
	}

	double Price = 0.0;
	if (!GetUnlockPrice(LevelTag, Price)) {
		UE_LOG(LogTemp, Warning, TEXT("UGlobalProgressSubsystem::TryUnlockLevel / No price in the DA"));
		return false;
	}

	if (!GlobalEconomyRef->TrySpendGlobalCurrency(Price)) {
		return false;
	}

	UnlockLevel(LevelTag);
	SaveManagerRef->SaveProgress(GlobalProgressSnapshot);
	return true;
}

bool UGlobalProgressSubsystem::GetUnlockPrice(const FGameplayTag& LevelTag, double& OutPrice) const {
	const ULevelDefinition* Definition = LevelRegistryRef->FindLevelDefinition(LevelTag);
	if (!Definition) {
		return false;
	}

	OutPrice = Definition->UnlockPrice;
	return true;
}

void UGlobalProgressSubsystem::UnlockLevel(const FGameplayTag& LevelTag) {
	GlobalProgressSnapshot.UnlockedLevels.AddTag(LevelTag);
}