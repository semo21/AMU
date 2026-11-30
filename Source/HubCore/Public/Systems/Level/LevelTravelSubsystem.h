// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"



#include "Subsystems/GameInstanceSubsystem.h"

#include "LevelTravelSubsystem.generated.h"

class ULevelRegistrySubsystem;
struct FGameplayTag;
/**
 * 
 */
UCLASS()
class HUBCORE_API ULevelTravelSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	void TravelToLevel(const FGameplayTag& LevelTag);

private:
	UPROPERTY()
	TObjectPtr<ULevelRegistrySubsystem> LevelRegistryRef;

};
