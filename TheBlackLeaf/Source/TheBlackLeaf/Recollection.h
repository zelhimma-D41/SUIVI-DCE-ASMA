#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Recollection.generated.h"

/** A piece of modern knowledge the hero can remember. Create one Data Asset per idea. */
UCLASS(BlueprintType)
class THEBLACKLEAF_API URecollection : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(MultiLine=true)) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 InsightCost = 2;
	/** Locals grow wary of strange knowledge. Added to Domain suspicion when recalled. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Suspicion = 2;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<TObjectPtr<URecollection>> Requires;
	/** Multiplies grain from fields (1.25 = +25%). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float FieldYieldBonus = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float IndustryBonus = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float DefenseBonus = 0.f;
};
