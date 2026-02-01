// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RelationsTable.generated.h"

UCLASS()
class GGJ2026TEST_API ARelationsTable : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARelationsTable();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void CreatePlates();
	void ColorTable();
	void TurnOnSelebration();
	void TurnOffSelebration();
	TArray<class UStaticMeshComponent*> _plates;
	TArray<class UMaterialInstanceDynamic*> _dynMats;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Relations")
	class UMaterialInterface* _plateMaterial;

private:
	int32 _cashRelations[16];
	bool CheckSelebration();
};
