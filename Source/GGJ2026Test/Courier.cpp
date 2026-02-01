#pragma optimize("", off)
#include "Courier.h"
#include "AIController.h"

const float ACourier::ArrivalRadius = 80.f;

ACourier::ACourier()
{
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ACourier::MoveTo(FVector WorldLocation)
{
	if (AAIController* AICtrl = Cast<AAIController>(GetController()))
	{
		AICtrl->MoveToLocation(WorldLocation, ArrivalRadius);
	}
}

#pragma optimize("", on)