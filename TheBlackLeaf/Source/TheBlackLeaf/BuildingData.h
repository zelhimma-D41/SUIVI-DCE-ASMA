#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BuildingData.generated.h"

UENUM(BlueprintType)
enum class EResource : uint8 { Grain, Timber, Stone, Iron, Coin };

USTRUCT(BlueprintType)
struct FResourceAmount
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite) EResource Type = EResource::Grain;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Amount = 0;
};

/** Data-driven definition of a building. One asset per building type. */
UCLASS(BlueprintType)
class THEBLACKLEAF_API UBuildingData : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMesh> Mesh;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FResourceAmount> Cost;
	/** Produced at the end of each season, indexed Spring..Winter (4 entries). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FResourceAmount> ProductionSpring, ProductionSummer, ProductionAutumn, ProductionWinter;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Housing = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Jobs = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float DefenseValue = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bIsField = false;
};
