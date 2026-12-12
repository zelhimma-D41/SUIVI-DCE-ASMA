#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BuildPlacementComponent.generated.h"

class UBuildingData; class ABuildingActor; class ADomainManager;

/** Lives on the hero. Shows a ghost building at the crosshair and places it on confirm. */
UCLASS(ClassGroup=(BlackLeaf), meta=(BlueprintSpawnableComponent))
class THEBLACKLEAF_API UBuildPlacementComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UBuildPlacementComponent();
	UPROPERTY(EditAnywhere, Category="Build") float MaxRange = 1500.f;
	UPROPERTY(EditAnywhere, Category="Build") float GridSize = 100.f;
	UPROPERTY(EditAnywhere, Category="Build") TSubclassOf<ABuildingActor> BuildingClass;

	UFUNCTION(BlueprintCallable) void BeginBuild(UBuildingData* Data);
	UFUNCTION(BlueprintCallable) void CancelBuild();
	UFUNCTION(BlueprintCallable) void RotateGhost(float Degrees);
	UFUNCTION(BlueprintCallable) bool ConfirmBuild();
	UFUNCTION(BlueprintPure) bool IsBuilding() const { return Ghost != nullptr; }

	virtual void TickComponent(float Dt, ELevelTick T, FActorComponentTickFunction* F) override;
private:
	UPROPERTY() TObjectPtr<ABuildingActor> Ghost;
	UPROPERTY() TObjectPtr<UBuildingData> Current;
	bool bValid = false;
	ADomainManager* FindDomain() const;
};
