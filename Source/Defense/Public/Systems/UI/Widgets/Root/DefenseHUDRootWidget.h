// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Systems/UI/Widgets/Root/GlobalHUDRootWidgetBase.h"
#include "DefenseHUDRootWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS(Abstract)
class DEFENSE_API UDefenseHUDRootWidget : public UGlobalHUDRootWidgetBase
{
	GENERATED_BODY()
	
public:
	void SetCurrency(double Amount);

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> Txt_Currency;
};
