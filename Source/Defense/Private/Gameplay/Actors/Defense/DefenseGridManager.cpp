// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/Actors/Defense/DefenseGridManager.h"

#include "Gameplay/Actors/Defense/DefenseTowerBase.h"
#include "Gameplay/Actors/Defense/DefenseEnemyBase.h"
#include "Systems/Economy/DefenseEconomySubsystem.h"

#include "EngineUtils.h"
#include "DrawDebugHelpers.h"

namespace {
	struct FDefensePathNode { 
		int32 TileIndex; 
		float Cost; 
	};

	struct FDefenseStep{
		int32 DX;
		int32 DY;
		float Cost;
	};
}


// Sets default values
ADefenseGridManager::ADefenseGridManager() {
	PrimaryActorTick.bCanEverTick = false;
}

void ADefenseGridManager::PostInitializeComponents() {
	Super::PostInitializeComponents();
	Tiles.SetNum(GridWidth * GridHeight);
	BuildNextWaypoints();
	DrawDebugField();
}

bool ADefenseGridManager::IsValidCoord(int32 X, int32 Y) const {
	return X >= 0 && X < GridWidth && Y >= 0 && Y < GridHeight;
}

int32 ADefenseGridManager::WorldToTileIndex(const FVector& WorldLocation) const {
	const FVector Local = WorldLocation - GetActorLocation();

	const int32 X = FMath::FloorToInt(Local.X / TileSize);
	const int32 Y = FMath::FloorToInt(Local.Y / TileSize);

	if (!IsValidCoord(X, Y)) return INDEX_NONE;

	return Y * GridWidth + X;
}

FVector ADefenseGridManager::TileIndexToWorld(int32 TileIndex) const {
	if (!Tiles.IsValidIndex(TileIndex)) return GetActorLocation();

	const int32 X = TileIndex % GridWidth;
	const int32 Y = TileIndex / GridWidth;

	// Offset by half a tile so the tower lands on the tile's center.
	const FVector Offset(
		(X + 0.5f) * TileSize,
		(Y + 0.5f) * TileSize,
		0.0f
	);

	return GetActorLocation() + Offset;
}

bool ADefenseGridManager::CanPlaceTower(int32 TileIndex) const {
	if (!Tiles.IsValidIndex(TileIndex)) return false;
	if (Tiles[TileIndex].IsOccupied()) return false;
	if (TileIndex == SpawnTileIndex || TileIndex == GoalTileIndex) return false;

	const TArray<bool> Reachable = GetReachableTiles(GoalTileIndex, TileIndex);
	if (!Reachable.IsValidIndex(SpawnTileIndex) || !Reachable[SpawnTileIndex]) return false;	

	for (TActorIterator<ADefenseEnemyBase> It(GetWorld()); It; ++It) {
		const int32 TargetTile = It->GetTargetTileIndex();
		const int32 StandingTile = WorldToTileIndex(It->GetActorLocation());

		if (TileIndex == TargetTile || TileIndex == StandingTile) return false;
		if (TargetTile != INDEX_NONE && !Reachable[TargetTile]) return false;
	}

	return true;
}

bool ADefenseGridManager::PlaceTower(int32 TileIndex, TSubclassOf<ADefenseTowerBase> TowerClass) {
	if (!TowerClass || !CanPlaceTower(TileIndex)) return false;

	UWorld* World = GetWorld();
	if (!World) return false;

	UDefenseEconomySubsystem* DefenseEconomy = World->GetSubsystem<UDefenseEconomySubsystem>();
	checkf(DefenseEconomy, TEXT("ADefenseGridManager::PlaceTower / No DefenseEconomySubsystem in this world. Is the GridManager placed in a Defense level?"));

	const double BuildCost = TowerClass->GetDefaultObject<ADefenseTowerBase>()->GetBuildCost();
	if (!DefenseEconomy->TrySpendCurrency(BuildCost)) {
		return false;
	}

	const FVector SpawnLocation = TileIndexToWorld(TileIndex);

	ADefenseTowerBase* Tower = World->SpawnActor<ADefenseTowerBase>(TowerClass, SpawnLocation, FRotator::ZeroRotator);
	if (!Tower) return false;

	Tiles[TileIndex].PlacedTower = Tower;
	BuildNextWaypoints();
	OnFieldChanged.Broadcast();
	DrawDebugField();	
	return true;
}

FVector ADefenseGridManager::GetSpawnLocation() const {
	return TileIndexToWorld(SpawnTileIndex);
}


TArray<bool> ADefenseGridManager::GetReachableTiles(int32 FromIndex, int32 BlockedIndex) const {
	TArray<bool> Visited;
	if (!Tiles.IsValidIndex(FromIndex)) return Visited;

	TQueue<int32> TileQueue;
	int32 Current = INDEX_NONE;

	Visited.SetNum(Tiles.Num());
	TileQueue.Enqueue(FromIndex);
	Visited[FromIndex] = true;

	const int32 Directions[4][2] = {
		{0, -1},
		{0, 1},
		{-1, 0},
		{1, 0}
	};

	while (!TileQueue.IsEmpty()) {
			TileQueue.Dequeue(Current);

			const int32 X = Current % GridWidth;
			const int32 Y = Current / GridWidth;

			for (int32 i = 0; i < 4; ++i) {
				const int32 NX = X + Directions[i][0];
				const int32 NY = Y + Directions[i][1];

				if (!IsValidCoord(NX, NY)) continue;

				const int32 NeighborIndex = NY * GridWidth + NX;
				if (Visited[NeighborIndex] || Tiles[NeighborIndex].IsOccupied() || NeighborIndex == BlockedIndex) continue;

				Visited[NeighborIndex] = true;
				TileQueue.Enqueue(NeighborIndex);
			}
	}

	return Visited;
}

void ADefenseGridManager::BuildNextWaypoints() {
	NextWaypoints.Init(INDEX_NONE, Tiles.Num());

	TArray<float> CostSoFar;
	CostSoFar.Init(TNumericLimits<float>::Max(), Tiles.Num());
	CostSoFar[GoalTileIndex] = 0.0f;

	const FDefenseStep Steps[8] = {
		{0, -1,		1.f},
		{0, 1,		1.f},
		{-1, 0,		1.f},
		{1, 0,		1.f},
		{-1, -1,	1.414f},
		{-1, 1,		1.414f},
		{1, -1,		1.414f},
		{1, 1,		1.414f}
	};

	auto Cheaper = [](const FDefensePathNode& A, const FDefensePathNode& B) {
		return A.Cost < B.Cost;
		};

	TArray<FDefensePathNode> Open;
	Open.HeapPush({ GoalTileIndex, 0.0f }, Cheaper);

	while (!Open.IsEmpty()) {
		FDefensePathNode Node;
		Open.HeapPop(Node, Cheaper);

		if (Node.Cost > CostSoFar[Node.TileIndex]) continue;

		const int32 X = Node.TileIndex % GridWidth;
		const int32 Y = Node.TileIndex / GridWidth;

		for (const FDefenseStep& Step : Steps) {
			const int32 NX = X + Step.DX;
			const int32 NY = Y + Step.DY;

			if (!IsValidCoord(NX, NY)) continue;

			// Block diagonal corner-cutting: both side tiles must be free.
			// For straight steps these are the current tile and the neighbor itself, so the check is harmless.
			if (Tiles[Y * GridWidth + NX].IsOccupied() || Tiles[NY * GridWidth + X].IsOccupied()) continue;			 

			const int32 NeighborIndex = NY * GridWidth + NX;

			int32 Target = Node.TileIndex;
			float NewCost = CostSoFar[Node.TileIndex] + Step.Cost;

			// Theta*: if the neighbor can see Node's parent, skip Node and point straight at the parent.
			const int32 Parent = NextWaypoints[Node.TileIndex];
			if (Parent != INDEX_NONE && HasLineOfSight(NeighborIndex, Parent)) {
				Target = Parent;
				NewCost = CostSoFar[Parent] + FVector2D::Distance(FVector2D(NX, NY), FVector2D(Parent % GridWidth, Parent / GridWidth));
			}

			if (NewCost < CostSoFar[NeighborIndex] && !Tiles[NeighborIndex].IsOccupied()) {
				CostSoFar[NeighborIndex] = NewCost;
				NextWaypoints[NeighborIndex] = Target;
				Open.HeapPush({ NeighborIndex, NewCost }, Cheaper);
			}
		}
	}
}

bool ADefenseGridManager::HasLineOfSight(int32 FromIndex, int32 ToIndex) const {
	if (!Tiles.IsValidIndex(FromIndex) || !Tiles.IsValidIndex(ToIndex)) return false;
	const int32 AX = FromIndex % GridWidth,	AY = FromIndex / GridWidth;
	const int32 BX = ToIndex % GridWidth,	BY = ToIndex / GridWidth;

	const int32 DX = FMath::Abs(BX - AX), StepX = FMath::Sign(BX - AX);
	const int32 DY = FMath::Abs(BY - AY), StepY = FMath::Sign(BY - AY);

	int32 X = AX, Y = AY;
	int32 NextH = DX, NextV = DY;
	
	while (X != BX || Y != BY) {
		if (NextV == NextH) {
			if (Tiles[Y*GridWidth + X+StepX].IsOccupied() || Tiles[(Y+StepY)*GridWidth + X].IsOccupied()) {
				return false;
			}
			X += StepX, Y += StepY;
			NextH += 2 * DX, NextV += 2 * DY;
		}
		else if (NextV < NextH) {
			X += StepX;
			NextV += 2 * DY;
		}
		else {
			Y += StepY;
			NextH += 2 * DX;
		}

		if (Tiles[Y * GridWidth + X].IsOccupied()) {
			return false;
		}
	}
	return true;
}

void ADefenseGridManager::DrawDebugField() const {
	if (!bDrawDebugField) return;
	FlushPersistentDebugLines(GetWorld());

	for (int32 i = 0; i < NextWaypoints.Num(); ++i) {
		if (NextWaypoints[i] == INDEX_NONE) continue;

		const FVector From = TileIndexToWorld(i) + FVector(0, 0, 50);
		const FVector To = TileIndexToWorld(NextWaypoints[i]) + FVector(0, 0, 50);
		DrawDebugDirectionalArrow(GetWorld(), From, To, 50.0f, FColor::Green, true, -1.0f, 0, 5.0f);
	}
}