// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "GGJ2026TestCharacter.h"
#include "Settlement.generated.h"

UCLASS()
class GGJ2026TEST_API ASettlement : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASettlement();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void RenderRays();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void GetMask(int maskId);
	int GetOwnMaskId();
	FVector GetRandomFriendLocation();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mask Id")
	int32 OwnMaskId;

	UPROPERTY(EditAnywhere, Category = "Courier")
	TSubclassOf<AGGJ2026TestCharacter> CourierClass;

	void SpawnCourier();

private:
	int32 _cashRelations[16];
	FTimerHandle _courierTimer;
};
