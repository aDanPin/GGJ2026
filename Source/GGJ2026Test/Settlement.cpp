// Fill out your copyright notice in the Description page of Project Settings.


#include "Settlement.h"
#include "GGJ2026TestCharacter.h"
#include "GGJ2026TestGameMode.h"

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

}

void ASettlement::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (auto character = Cast<AGGJ2026TestCharacter>(OtherActor))
	{
		GetMask(character->GetOwnMaskId());
		character->GetMask(GetOwnMaskId());

		
		if (AGGJ2026TestGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGGJ2026TestGameMode>() : nullptr) {
			GM->Relations.OnPass(character->GetOwnMaskId(), GetOwnMaskId());
		}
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
