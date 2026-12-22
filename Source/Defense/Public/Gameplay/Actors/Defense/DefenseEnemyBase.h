// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Actor.h"

#include "DefenseEnemyBase.generated.h"

struct FDamageEvent;

class UStaticMeshComponent;
class ADefenseGridManager;
class ADefenseEnemyBase;

DECLARE_MULTICAST_DELEGATE(FOnDefenseEnemyReachedGoal);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnDefenseEnemyKilled, ADefenseEnemyBase*);

UCLASS()
class DEFENSE_API ADefenseEnemyBase : public AActor
{
	GENERATED_BODY()

public:
	ADefenseEnemyBase();
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void InitPath(ADefenseGridManager* InGrid);
	int32 GetTargetTileIndex() const { return TargetTileIndex; }
	double GetKillReward() const { return KillReward; }

	FOnDefenseEnemyReachedGoal OnReachedGoal;
	FOnDefenseEnemyKilled OnKilled;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UStaticMeshComponent> Body;

	UPROPERTY(VisibleInstanceOnly, Category = "Enemy")
	TObjectPtr<ADefenseGridManager> GridManager;
	UPROPERTY(VisibleInstanceOnly, Category = "Enemy")
	int32 TargetTileIndex = INDEX_NONE;
	UPROPERTY(VisibleInstanceOnly, Category = "Enemy")
	int32 SegmentStartTileIndex = INDEX_NONE;
	UPROPERTY(VisibleInstanceOnly, Category = "Enemy")
	float CurrentHP = 0.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy", meta = (ClampMin = "0"))
	double KillReward = 10.0;

	UPROPERTY(EditAnywhere, Category = "Enemy")
	float MoveSpeed = 100.0f;
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float MaxHP = 100.0f;	

private:
	void HandleFieldChanged();
};
