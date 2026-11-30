// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Level/LevelTravelSubsystem.h"
#include "Systems/Level/LevelRegistrySubsystem.h"
#include "Systems/Level/Data/LevelDefinition.h"

#include "Kismet/GameplayStatics.h"

#include "GameplayTagContainer.h"

void ULevelTravelSubsystem::Initialize(FSubsystemCollectionBase& Collection) {
	Super::Initialize(Collection);

	LevelRegistryRef = Collection.InitializeDependency<ULevelRegistrySubsystem>();
	checkf(LevelRegistryRef, TEXT("ULevelTravelSubsystem::Initialize / LevelRegistryRef is not loaded"));
	
}

void ULevelTravelSubsystem::TravelToLevel(const FGameplayTag& LevelTag) {
	const ULevelDefinition* Definition = LevelRegistryRef->FindLevelDefinition(LevelTag);

	if (!Definition) {
		UE_LOG(LogTemp, Warning, TEXT("ULevelTravelSubsystem::TravelToLevel / %s is not registered in LevelRegistry"), *LevelTag.ToString());
		return;
	}

	if (Definition->Map.IsNull()) {
		UE_LOG(LogTemp, Warning, TEXT("ULevelTravelSubsystem::TravelToLevel / %s does not have map"), *LevelTag.ToString());
		return;
	}

	UGameplayStatics::OpenLevelBySoftObjectPtr(GetGameInstance(), Definition->Map);
}