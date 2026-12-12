#include "DomainManager.h"
#include "BuildingActor.h"
#include "Recollection.h"

ADomainManager::ADomainManager() { PrimaryActorTick.bCanEverTick = true; }

void ADomainManager::BeginPlay()
{
	Super::BeginPlay();
	Stock.Add(EResource::Grain, 36); Stock.Add(EResource::Timber, 24);
	Stock.Add(EResource::Stone, 4);  Stock.Add(EResource::Iron, 0); Stock.Add(EResource::Coin, 0);
	OnDomainChanged.Broadcast();
}

void ADomainManager::Tick(float Dt)
{
	Super::Tick(Dt);
	if (SeasonIndex >= TotalSeasons) return;
	Clock += Dt;
	if (Clock >= SecondsPerSeason) { Clock = 0.f; EndSeason(); }
}

float ADomainManager::GetSeasonProgress() const { return SecondsPerSeason > 0 ? Clock / SecondsPerSeason : 0.f; }

int32 ADomainManager::GetHousing() const
{
	int32 H = 6;
	for (const ABuildingActor* B : Buildings) if (B && B->Data) H += B->Data->Housing;
	return H;
}

float ADomainManager::GetDefense() const
{
	float D = 2.f, Bonus = 0.f;
	for (const ABuildingActor* B : Buildings) if (B && B->Data) D += B->Data->DefenseValue;
	for (const URecollection* R : Recalled) if (R) Bonus += R->DefenseBonus;
	return D * (1.f + Bonus);
}

float ADomainManager::FieldYieldMultiplier() const
{
	float M = 1.f;
	for (const URecollection* R : Recalled) if (R) M += R->FieldYieldBonus;
	return M;
}

bool ADomainManager::CanAfford(const TArray<FResourceAmount>& Cost) const
{
	for (const FResourceAmount& C : Cost) { const int32* Have = Stock.Find(C.Type); if (!Have || *Have < C.Amount) return false; }
	return true;
}

bool ADomainManager::Spend(const TArray<FResourceAmount>& Cost)
{
	if (!CanAfford(Cost)) return false;
	for (const FResourceAmount& C : Cost) Stock[C.Type] -= C.Amount;
	OnDomainChanged.Broadcast();
	return true;
}

void ADomainManager::Add(EResource Type, int32 Amount)
{
	int32& V = Stock.FindOrAdd(Type); V = FMath::Max(0, V + Amount);
	OnDomainChanged.Broadcast();
}

bool ADomainManager::Recall(URecollection* Idea)
{
	if (!Idea || Recalled.Contains(Idea) || Insight < Idea->InsightCost) return false;
	for (URecollection* Req : Idea->Requires) if (!Recalled.Contains(Req)) return false;
	Insight -= Idea->InsightCost;
	Suspicion = FMath::Clamp(Suspicion + Idea->Suspicion, 0, 100);
	Recalled.Add(Idea);
	OnDomainChanged.Broadcast();
	return true;
}

void ADomainManager::RegisterBuilding(ABuildingActor* B) { if (B) { Buildings.AddUnique(B); OnDomainChanged.Broadcast(); } }

void ADomainManager::EndSeason()
{
	const ESeason S = GetSeason();
	for (ABuildingActor* B : Buildings) if (B) B->Produce(S, this);

	// Everyone eats 1 grain per season; winter needs fuel.
	int32& Grain = Stock.FindOrAdd(EResource::Grain);
	Grain -= Population;
	if (Grain < 0) { Population = FMath::Max(0, Population + Grain / 2); Loyalty = FMath::Max(0, Loyalty - 10); Grain = 0; }
	if (S == ESeason::Winter) { int32& T = Stock.FindOrAdd(EResource::Timber); T = FMath::Max(0, T - FMath::CeilToInt(Population / 5.f)); }
	if (Population < GetHousing() && Grain >= Population * 1.5f && Loyalty >= 30)
		Population = FMath::Min(GetHousing(), Population + FMath::Max(1, FMath::RoundToInt(Population * 0.1f)));
	Insight = FMath::Clamp(Insight + 1, 0, 8);
	Suspicion = FMath::Max(0, Suspicion - 2);

	++SeasonIndex;
	OnSeasonChanged.Broadcast(GetSeason(), GetYearBCE());
	OnDomainChanged.Broadcast();
}
