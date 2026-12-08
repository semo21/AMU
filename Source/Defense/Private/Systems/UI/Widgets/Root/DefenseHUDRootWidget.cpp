// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/UI/Widgets/Root/DefenseHUDRootWidget.h"

#include "Components/TextBlock.h"

void UDefenseHUDRootWidget::SetCurrency(double Amount) {
	if (Txt_Currency) {
		Txt_Currency->SetText(FText::AsNumber(Amount));
	}
}
