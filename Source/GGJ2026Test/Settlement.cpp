// Fill out your copyright notice in the Description page of Project Settings.


#include "Settlement.h"
#include "Courier.h"
#include "GGJ2026TestCharacter.h"
#include "GGJ2026TestGameMode.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ASettlement::ASettlement()
{
 	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ASettlement::BeginPlay()
{
	Super::BeginPlay();
	if (USphereComponent* SphereCollision = FindComponentByClass<USphereComponent>())
	{
		SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ASettlement::HandleOverlap);
	}
	GetWorld()->GetTimerManager().SetTimer(_courierTimer, this, &ASettlement::SpawnCourier, 5.f, true);
}

// Called every frame
void ASettlement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RenderRays();
}

void ASettlement::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (auto character = Cast<AGGJ2026TestCharacter>(OtherActor))
	{
		int32 from = character->GetOwnMaskId();
		int32 to = GetOwnMaskId();
		if (AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr) {
			GM->Relations.OnPass(from, to);
		}

		GetMask(character->GetOwnMaskId());
		character->GetMask(GetOwnMaskId());
	}
}

void ASettlement::GetMask(int maskId)
{
	if (AGGJ2026TestGameMode* GM = GetWorld() ? Cast<AGGJ2026TestGameMode>(GetWorld()->GetAuthGameMode()) : nullptr)
	{
		GM->Relations.OnPass(maskId, GetOwnMaskId());
	}
}

int ASettlement::GetOwnMaskId()
{
	return OwnMaskId;
}

void ASettlement::SpawnCourier()
{
	if (!CourierClass) return;
	FVector dest = GetRandomFriendLocation();
	if (dest.Equals(FVector::ZeroVector)) return;
	FActorSpawnParameters sp;
	sp.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	AGGJ2026TestCharacter* C = GetWorld()->SpawnActor<AGGJ2026TestCharacter>(CourierClass, GetActorLocation() + FVector(0, 0, 100), FRotator::ZeroRotator, sp);
	if (C)
	{
		C->SwitchMask(GetOwnMaskId());
		C->MoveTo(dest);
	}
}

FVector ASettlement::GetRandomFriendLocation()
{
	TArray<ASettlement*> Friends;
	AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr;
	if (!GM) return FVector::ZeroVector;
	int32 myId = GetOwnMaskId();
	for (TActorIterator<ASettlement> It(GetWorld()); It; ++It)
	{
		ASettlement* Other = *It;
		if (Other && Other != this && _cashRelations[myId * 4 + Other->GetOwnMaskId()] != -1)
			Friends.Add(Other);
	}
	if (Friends.Num() == 0) return FVector::ZeroVector;
	return Friends[FMath::RandRange(0, Friends.Num() - 1)]->GetActorLocation();
}

void ASettlement::RenderRays()
{
	AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr;
	if (!GM) return;
	int32 relations[16];
	FMemory::Memcpy(relations, GM->Relations.Relations, sizeof(relations));

	int idx = 0;
	for (TActorIterator<ASettlement> It(GetWorld()); It; ++It)
	{
		ASettlement* Other = *It;
		FVector Start = GetActorLocation();
		if (Other && Other != this)
		{
			int actionRelation = relations[GetOwnMaskId() * 4 + Other->GetOwnMaskId()];
			FVector Dir = (Other->GetActorLocation() - Start).GetSafeNormal();
			
			UStaticMeshComponent* relMesh = nullptr;
			TArray<UStaticMeshComponent*> Meshes;
			GetComponents<UStaticMeshComponent>(Meshes);
			FName meshName(*FString::Printf(TEXT("relation%d"), idx));
			for (UStaticMeshComponent* M : Meshes)
			{
				if (M->GetFName().IsEqual(meshName)) { relMesh = M; break; }
			}
			if (relMesh)
			{
				relMesh->SetWorldLocation(Start + Dir * 200.f);
				relMesh->SetVisibility(true);
				FLinearColor Col;
				switch (actionRelation)
				{
					case 1:  Col = FLinearColor::Green; break;
					case 0:  Col = FLinearColor::White; break;
					case -1: Col = FLinearColor::Red; break;
					default: Col = FLinearColor::Blue; break;
				}
				UMaterialInstanceDynamic* MI = relMesh->CreateDynamicMaterialInstance(0);
				MI->SetVectorParameterValue(FName("Color"), Col);
			}
			++idx;
		}
	}
	FMemory::Memcpy(_cashRelations, relations, sizeof(relations));
}

