// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Gameplay/Types/DefenseTypes.h"
#include "Systems/MyWorldSubsystemBase.h"
#include "Systems/Economy/Data/DefenseEconomySnapshot.h"

#include "DefenseUISubsystem.generated.h"

class UDefenseUISettings;
class UDefenseResultWidget;
class UDefenseEconomySubsystem;
class UDefenseHUDRootWidget;
class AMyPlayerController;
/**
 * 
 */
UCLASS(Config=Game, DefaultConfig)
class DEFENSE_API UDefenseUISubsystem : public UMyWorldSubsystemBase
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	void InitializeHUD();
	void ShowResult(APlayerController* PC, EDefenseMatchState Result);

protected:
	virtual TSubclassOf<AGameModeBase> GetRequiredGameModeClass() const override;

private:
	UFUNCTION()
	void HandleDefenseEconomyChanged(const FDefenseEconomySnapshot& Snapshot);

	UPROPERTY()
	TObjectPtr<UDefenseEconomySubsystem> DefenseEconomyRef;
	UPROPERTY()
	TObjectPtr<UDefenseHUDRootWidget> DefenseRoot;

	UPROPERTY(Config)
	TSoftObjectPtr<UDefenseUISettings> UISettingsAsset;
	UPROPERTY(Transient)
	TObjectPtr<UDefenseUISettings> UISettings;

	UPROPERTY()
	TObjectPtr<UDefenseResultWidget> ResultWidget;
};
