#include "BuildingActor.h"
#include "BuildingData.h"
#include "Components/StaticMeshComponent.h"

ABuildingActor::ABuildingActor()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
}

void ABuildingActor::Init(UBuildingData* InData)
{
	Data = InData;
	if (Data && Data->Mesh) Mesh->SetStaticMesh(Data->Mesh);
}

void ABuildingActor::Produce(ESeason Season, ADomainManager* Domain)
{
	if (!Data || !Domain) return;
	const TArray<FResourceAmount>* P = nullptr;
	switch (Season)
	{
	case ESeason::Spring: P = &Data->ProductionSpring; break;
	case ESeason::Summer: P = &Data->ProductionSummer; break;
	case ESeason::Autumn: P = &Data->ProductionAutumn; break;
	default:              P = &Data->ProductionWinter; break;
	}
	for (const FResourceAmount& R : *P)
	{
		float Amount = R.Amount;
		if (Data->bIsField && R.Type == EResource::Grain) Amount *= Domain->FieldYieldMultiplier();
		Domain->Add(R.Type, FMath::RoundToInt(Amount));
	}
}

void ABuildingActor::SetGhost(bool bValid)
{
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetRenderCustomDepth(true);
	Mesh->SetCustomDepthStencilValue(bValid ? 1 : 2); // drive an outline post-process: 1 = green, 2 = red
}
