// Fill out your copyright notice in the Description page of Project Settings.


#include "Settlement.h"
#include "GGJ2026TestCharacter.h"
#include "GGJ2026TestGameMode.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"

// Sets default values
ASettlement::ASettlement()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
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

void ASettlement::RenderRays()
{
	AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr;
	if (!GM) return;
	int32 relations[16];
	FMemory::Memcpy(relations, GM->Relations.Relations, sizeof(relations));
	
	for (TActorIterator<ASettlement> It(GetWorld()); It; ++It)
	{
		ASettlement* Other = *It;
		FVector Start = GetActorLocation();
		if (Other && Other != this)
		{
			int actionRelation = relations[GetOwnMaskId() * 4 + Other->GetOwnMaskId()];
			switch (actionRelation)
			{
				case 1:
					DrawDebugLine(GetWorld(), Start, FMath::Lerp(Start, Other->GetActorLocation(), 0.25), FColor::Green, false, -1, 0, 9);
					break;
				case 0:
					DrawDebugLine(GetWorld(), Start, FMath::Lerp(Start, Other->GetActorLocation(), 0.25), FColor::White, false, -1, 0, 9);
					break;
				case -1:
					DrawDebugLine(GetWorld(), Start, FMath::Lerp(Start, Other->GetActorLocation(), 0.25), FColor::Red, false, -1, 0, 9);
					break;
				default:
					DrawDebugLine(GetWorld(), Start, FMath::Lerp(Start, Other->GetActorLocation(), 0.25), FColor::Blue, false, -1, 0, 9);
					break;
			}
		}
	}
}

