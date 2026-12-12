#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DomainManager.h"
#include "BuildingActor.generated.h"

class UBuildingData;

UCLASS()
class THEBLACKLEAF_API ABuildingActor : public AActor
{
	GENERATED_BODY()
public:
	ABuildingActor();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, ExposeOnSpawn=true) TObjectPtr<UBuildingData> Data;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;

	/** Applies the building's data (mesh) after Data is set. */
	UFUNCTION(BlueprintCallable) void Init(UBuildingData* InData);
	void Produce(ESeason Season, ADomainManager* Domain);
	void SetGhost(bool bValid);
};
