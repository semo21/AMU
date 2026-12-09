// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "DefenseGridManager.generated.h"

class ADefenseTowerBase;

USTRUCT()
struct FDefenseTileData {
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<ADefenseTowerBase> PlacedTower = nullptr;

	bool IsOccupied() const { return PlacedTower != nullptr; }
};

DECLARE_MULTICAST_DELEGATE(FOnDefensePathChanged);

UCLASS()
class DEFENSE_API ADefenseGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADefenseGridManager();

	int32 WorldToTileIndex(const FVector& WorldLocation) const;
	FVector TileIndexToWorld(int32 TileIndex) const;
	bool CanPlaceTower(int32 TileIndex) const;
	bool PlaceTower(int32 TileIndex, TSubclassOf<ADefenseTowerBase> TowerClass);
	TArray<int32> FindPath(int32 StartIndex, int32 GoalIndex, int32 BlockedIndex = INDEX_NONE) const;	
	
	FVector GetSpawnLocation() const;
	const TArray<int32>& GetCurrentPath() const { return CurrentPath; }
	TArray<int32> FindPathToGoal(int32 FromTile) const;

	FOnDefensePathChanged OnPathChanged;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

	UPROPERTY(EditAnywhere, Category="Grid")
	int32 GridWidth = 10;

	UPROPERTY(EditAnywhere, Category="Grid")
	int32 GridHeight = 10;
	
	UPROPERTY(EditAnywhere, Category="Grid")
	float TileSize = 100.0f;

	UPROPERTY(EditAnywhere, Category="Path")
	int32 SpawnTileIndex = 0;

	UPROPERTY(EditAnywhere, Category="Path")
	int32 GoalTileIndex = 99;

private:
	bool IsValidCoord(int32 X, int32 Y) const;
	void BuildNextWaypoints();

	UPROPERTY()
	TArray<FDefenseTileData> Tiles;
	UPROPERTY()
	TArray<int32> CurrentPath;
	UPROPERTY()
	TArray<int32> NextWaypoints;

	void RecalculatePath();
	void DrawDebugPath() const;
	TArray<bool> GetReachableTiles(int32 FromIndex, int32 BlockedIndex = INDEX_NONE) const;
};
