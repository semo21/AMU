// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DefenseEconomySettings.generated.h"

/**
 * 
 */
UCLASS()
class DEFENSE_API UDefenseEconomySettings : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category="Economy", meta=(ClampMin="0.0"))
	double VictoryReward = 100.0;
	
	UPROPERTY(EditDefaultsOnly, Category = "Economy", meta = (ClampMin = "0.0"))
	double DefeatReward = 50.0;

	UPROPERTY(EditDefaultsOnly, Category = "Economy", meta = (ClampMin = "0.0"))
	double StartingCurrency = 500.0;

	UPROPERTY(EditDefaultsOnly, Category = "Economy", meta = (ClampMin = "0.0"))
	double WaveClearReward = 20.0;
};
