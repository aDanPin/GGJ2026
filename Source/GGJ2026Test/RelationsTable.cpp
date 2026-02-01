// Fill out your copyright notice in the Description page of Project Settings.


#include "RelationsTable.h"
#include "GGJ2026TestGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
ARelationsTable::ARelationsTable()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

// Called when the game starts or when spawned
void ARelationsTable::BeginPlay()
{
	Super::BeginPlay();
	TurnOffSelebration();
	CreatePlates();
	ColorTable();
}

// Called every frame
void ARelationsTable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	ColorTable();
}

void ARelationsTable::CreatePlates() {
	_plates.Empty();
	_dynMats.Empty();
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
	const float Spacing = 110.f;
	for (int i = 0; i < 16; ++i) {
		int Row = i / 4, Col = i % 4;
		UStaticMeshComponent* Plate = NewObject<UStaticMeshComponent>(this, *FString::Printf(TEXT("Plate_%d"), i));
		Plate->SetStaticMesh(Mesh);
		Plate->RegisterComponent();
		Plate->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		Plate->SetRelativeLocation(FVector(Col * Spacing, Row * Spacing, 0));
		Plate->SetMaterial(0, UMaterialInstanceDynamic::Create(_plateMaterial, this));	
		_plates.Add(Plate);
	
	}
}

void ARelationsTable::ColorTable()
{
	AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr;
	if (!GM || _plates.Num() != 16) return;
	int32 relations[16];
	FMemory::Memcpy(relations, GM->Relations.Relations, sizeof(relations));
	for (int i = 0; i < 16; ++i)
	{
		if(relations[i] == _cashRelations[i]) continue; 
		
		int Row = i / 4, Col = i % 4;
		if (Row == Col) {
			_plates[i]->CreateDynamicMaterialInstance(0)->SetScalarParameterValue(FName("Opacity"), 0.0f);
			continue;
		}

		switch (relations[i])
		{
			case -1:
				_plates[i]->CreateDynamicMaterialInstance(0)->SetVectorParameterValue(FName("Color"), FLinearColor::Red);
				break;
			case 0:
			    _plates[i]->CreateDynamicMaterialInstance(0)->SetVectorParameterValue(FName("Color"), FLinearColor::Yellow);
				break;
			case 1:
			    _plates[i]->CreateDynamicMaterialInstance(0)->SetVectorParameterValue(FName("Color"), FLinearColor::Green);
				break;
			default:
			    _plates[i]->CreateDynamicMaterialInstance(0)->SetVectorParameterValue(FName("Color"), FLinearColor::Blue);
				break;
		}
	}
	FMemory::Memcpy(_cashRelations, relations, sizeof(relations));

	if (CheckSelebration()) {
		TurnOnSelebration();
	}
}

void ARelationsTable::TurnOnSelebration()
{
	TArray<UParticleSystemComponent*> Particles;
	GetComponents<UParticleSystemComponent>(Particles);
	for (UParticleSystemComponent* P : Particles) P->SetVisibility(true);

	TArray<UPointLightComponent*> Lights;
	GetComponents<UPointLightComponent>(Lights);
	for (UPointLightComponent* L : Lights) L->SetVisibility(true);
}

void ARelationsTable::TurnOffSelebration()
{
	TArray<UParticleSystemComponent*> Particles;
	GetComponents<UParticleSystemComponent>(Particles);
	for (UParticleSystemComponent* P : Particles) P->SetVisibility(false);

	TArray<UPointLightComponent*> Lights;
	GetComponents<UPointLightComponent>(Lights);
	for (UPointLightComponent* L : Lights) L->SetVisibility(false);
}

bool ARelationsTable::CheckSelebration()
{
	for (int i = 0; i < 16; ++i) {
		int Row = i / 4, Col = i % 4;
		if (Row == Col) continue;
		if (_cashRelations[i] != 1) {
			return false;
		}
	}

	return true;
}