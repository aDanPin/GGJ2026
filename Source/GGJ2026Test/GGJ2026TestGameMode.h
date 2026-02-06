// Copyright Epic Games, Inc. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GGJ2026TestGameMode.generated.h"

USTRUCT(BlueprintType)
struct FRelationMatrix
{
	GENERATED_BODY()

	UPROPERTY()
	// TODO: Switch from int32 to common int or char
	int32 Relations[16];

	int32& At(int32 i, int32 j) { return Relations[i * 4 + j]; }

	void FillRandom()
	{
		for (int32 i = 0; i < 16; ++i)
			Relations[i] = FMath::RandRange(0, 2) - 1;
	}

	void OnPass(int32 From, int32 To)
	{
		if (From <= -1 || From >= 4) { return; }
		if (To <= -1 || To >= 4) { return; }

		int32 newRelations[16];
		FMemory::Memcpy(newRelations, Relations, sizeof(newRelations));
		for (int32 i = 0; i < 4; ++i) {
			if (i == From) { continue; }
			if (i == To) {
				At(To, From) += 1;
				continue;
			}

			newRelations[i * 4 + From] += At(i, To);
		}
		FMemory::Memcpy(Relations, newRelations, sizeof(Relations));

		Normilize();
	}

	void Normilize() {
		for (int32 i = 0; i < 16; ++i) {
			if (Relations[i] < -1)  Relations[i] = -1;
			if (Relations[i] > 1)  Relations[i] = 1;
		}
	}
};

UCLASS(minimalapi)
class AGGJ2026TestGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGGJ2026TestGameMode();

	FRelationMatrix Relations;
};
