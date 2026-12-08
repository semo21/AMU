// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Systems/MyWorldSubsystemBase.h"
#include "Gameplay/Types/DefenseTypes.h"
#include "Systems/Economy/Data/DefenseEconomySnapshot.h"

#include "DefenseEconomySubsystem.generated.h"

class UDefenseEconomySettings;
class ADefenseEnemyBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDefenseEconomyChanged, const FDefenseEconomySnapshot&, Snapshot);
/**
 * 
 */
UCLASS(Config=Game, DefaultConfig)
class DEFENSE_API UDefenseEconomySubsystem : public UMyWorldSubsystemBase
{
	GENERATED_BODY()

	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	UFUNCTION(BlueprintPure, Category = "Economy|Defense")
	const FDefenseEconomySnapshot& GetSnapshot() const { return DefenseEconomySnapshot; }

	double CalculateSettlementReward(EDefenseMatchState Result) const;
	void AddCurrency(double Amount);	
	bool TrySpendCurrency(double Amount);
	void GrantKillReward(const ADefenseEnemyBase* Enemy);
	void GrantWaveClearReward();

	UPROPERTY(BlueprintAssignable, Category="Economy|Defense")
	FOnDefenseEconomyChanged OnDefenseEconomyChanged;

protected:
	virtual TSubclassOf<AGameModeBase> GetRequiredGameModeClass() const override;

private:
	UPROPERTY(Config)
	TSoftObjectPtr<UDefenseEconomySettings> DefenseEconomySettingsAsset;
	UPROPERTY(Transient)
	TObjectPtr<UDefenseEconomySettings> DefenseEconomySettings;
	UPROPERTY()
	FDefenseEconomySnapshot DefenseEconomySnapshot;

};
