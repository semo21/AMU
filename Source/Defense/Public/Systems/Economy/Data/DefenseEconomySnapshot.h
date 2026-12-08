#pragma once

#include "CoreMinimal.h"

#include "DefenseEconomySnapshot.generated.h"

USTRUCT(BlueprintType)
struct FDefenseEconomySnapshot 
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	double Currency = 0.0;
};