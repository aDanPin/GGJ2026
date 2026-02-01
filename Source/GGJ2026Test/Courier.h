// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GGJ2026TestCharacter.h"
#include "Courier.generated.h"

UCLASS(Blueprintable)
class GGJ2026TEST_API ACourier : public AGGJ2026TestCharacter
{
	GENERATED_BODY()

public:
	ACourier();
	void MoveTo(FVector WorldLocation);

private:
	static const float ArrivalRadius;
};
