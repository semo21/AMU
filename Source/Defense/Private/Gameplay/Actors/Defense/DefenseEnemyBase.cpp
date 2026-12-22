// Fill out your copyright notice in the Description page of Project Settings.

#include "Gameplay/Actors/Defense/DefenseEnemyBase.h"
#include "Gameplay/Actors/Defense/DefenseGridManager.h"

#include "Engine/DamageEvents.h"

// Sets default values
ADefenseEnemyBase::ADefenseEnemyBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ADefenseEnemyBase::BeginPlay(){
	Super::BeginPlay();
	CurrentHP = MaxHP;	
}

void ADefenseEnemyBase::EndPlay(EEndPlayReason::Type EndPlayReason) {
	if (GridManager) {
		GridManager->OnFieldChanged.RemoveAll(this);
	}
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ADefenseEnemyBase::Tick(float DeltaTime){
	Super::Tick(DeltaTime);

	if (!GridManager) return;	
	
	double Budget = MoveSpeed * DeltaTime;

	while (Budget > 0) {
		const FVector TargetPos = GridManager->TileIndexToWorld(TargetTileIndex);
		const double Dist = FVector::Dist(GetActorLocation(), TargetPos);

		if (Budget >= Dist) {
			SetActorLocation(TargetPos);
			Budget -= Dist;
			SegmentStartTileIndex = TargetTileIndex;
			TargetTileIndex = GridManager->GetNextWaypoint(TargetTileIndex);
			if (TargetTileIndex == INDEX_NONE) {
				OnReachedGoal.Broadcast();
				Destroy();
				return;
			}			
		}
		else {
			SetActorLocation(GetActorLocation() + (TargetPos - GetActorLocation()).GetSafeNormal() * Budget);
			Budget = 0;
		}
	}
}

float ADefenseEnemyBase::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) {
	const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (AppliedDamage <= 0.0f || CurrentHP <= 0.0f) return 0.0f;

	CurrentHP -= AppliedDamage;
	UE_LOG(LogTemp, Warning, TEXT("ADefenseEnemyBase::TakeDamage: Remaining HP %f"), CurrentHP);

	if (CurrentHP <= 0.0f) {
		OnKilled.Broadcast(this);
		Destroy();
	}
	return AppliedDamage;
}

void ADefenseEnemyBase::InitPath(ADefenseGridManager* InGrid) {
	if (!InGrid) return;
	GridManager = InGrid;
	
	GridManager->OnFieldChanged.AddUObject(this, &ADefenseEnemyBase::HandleFieldChanged);
	const int32 StartIndex = GridManager->WorldToTileIndex(GetActorLocation());
	SegmentStartTileIndex = StartIndex;
	TargetTileIndex = GridManager->GetNextWaypoint(StartIndex);
}

void ADefenseEnemyBase::HandleFieldChanged() {
	if (GridManager->HasLineOfSight(SegmentStartTileIndex, TargetTileIndex)) {
		return;
	}

	const int32 StandingTile = GridManager->WorldToTileIndex(GetActorLocation());
	SegmentStartTileIndex = StandingTile;
	TargetTileIndex = StandingTile;
}