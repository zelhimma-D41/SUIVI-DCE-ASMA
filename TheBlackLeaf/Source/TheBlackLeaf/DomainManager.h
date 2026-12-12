#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuildingData.h"
#include "DomainManager.generated.h"

class URecollection;
class ABuildingActor;

UENUM(BlueprintType)
enum class ESeason : uint8 { Spring, Summer, Autumn, Winter };

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSeasonChanged, ESeason, NewSeason, int32, YearBCE);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDomainChanged);

/** Place exactly one in the level. Owns the stockpile, population and the season clock. */
UCLASS()
class THEBLACKLEAF_API ADomainManager : public AActor
{
	GENERATED_BODY()
public:
	ADomainManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Domain") FString DomainName = TEXT("Qinghe");
	UPROPERTY(EditAnywhere, Category="Clock") float SecondsPerSeason = 360.f;
	UPROPERTY(EditAnywhere, Category="Clock") int32 StartYearBCE = 262;
	UPROPERTY(EditAnywhere, Category="Clock") int32 TotalSeasons = 32;

	UPROPERTY(BlueprintReadOnly, Category="State") int32 SeasonIndex = 0;
	UPROPERTY(BlueprintReadOnly, Category="State") int32 Population = 8;
	UPROPERTY(BlueprintReadOnly, Category="State") int32 Loyalty = 60;
	UPROPERTY(BlueprintReadOnly, Category="State") int32 Renown = 0;
	UPROPERTY(BlueprintReadOnly, Category="State") int32 Suspicion = 8;
	UPROPERTY(BlueprintReadOnly, Category="State") int32 Insight = 1;
	UPROPERTY(BlueprintReadOnly, Category="State") TMap<EResource, int32> Stock;
	UPROPERTY(BlueprintReadOnly, Category="State") TSet<TObjectPtr<URecollection>> Recalled;

	UPROPERTY(BlueprintAssignable) FOnSeasonChanged OnSeasonChanged;
	UPROPERTY(BlueprintAssignable) FOnDomainChanged OnDomainChanged;

	UFUNCTION(BlueprintPure) ESeason GetSeason() const { return (ESeason)(SeasonIndex % 4); }
	UFUNCTION(BlueprintPure) int32 GetYearBCE() const { return StartYearBCE - SeasonIndex / 4; }
	UFUNCTION(BlueprintPure) float GetSeasonProgress() const;
	UFUNCTION(BlueprintPure) int32 GetHousing() const;
	UFUNCTION(BlueprintPure) float GetDefense() const;

	UFUNCTION(BlueprintPure) bool CanAfford(const TArray<FResourceAmount>& Cost) const;
	UFUNCTION(BlueprintCallable) bool Spend(const TArray<FResourceAmount>& Cost);
	UFUNCTION(BlueprintCallable) void Add(EResource Type, int32 Amount);
	UFUNCTION(BlueprintCallable) bool Recall(URecollection* Idea);
	UFUNCTION(BlueprintPure) float FieldYieldMultiplier() const;
	UFUNCTION(BlueprintCallable) void RegisterBuilding(ABuildingActor* B);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	void EndSeason();

	float Clock = 0.f;
	UPROPERTY() TArray<TObjectPtr<ABuildingActor>> Buildings;
};
