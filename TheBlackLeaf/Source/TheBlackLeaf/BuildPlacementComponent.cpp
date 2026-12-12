#include "BuildPlacementComponent.h"
#include "BuildingActor.h"
#include "BuildingData.h"
#include "DomainManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"

UBuildPlacementComponent::UBuildPlacementComponent() { PrimaryComponentTick.bCanEverTick = true; }

ADomainManager* UBuildPlacementComponent::FindDomain() const
{
	return Cast<ADomainManager>(UGameplayStatics::GetActorOfClass(this, ADomainManager::StaticClass()));
}

void UBuildPlacementComponent::BeginBuild(UBuildingData* Data)
{
	CancelBuild();
	if (!Data || !BuildingClass) return;
	Current = Data;
	FActorSpawnParameters P; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Ghost = GetWorld()->SpawnActor<ABuildingActor>(BuildingClass, FTransform::Identity, P);
	if (Ghost) { Ghost->Init(Data); Ghost->SetGhost(false); }
}

void UBuildPlacementComponent::CancelBuild() { if (Ghost) Ghost->Destroy(); Ghost = nullptr; Current = nullptr; }

void UBuildPlacementComponent::RotateGhost(float Degrees) { if (Ghost) Ghost->AddActorWorldRotation(FRotator(0, Degrees, 0)); }

void UBuildPlacementComponent::TickComponent(float Dt, ELevelTick T, FActorComponentTickFunction* F)
{
	Super::TickComponent(Dt, T, F);
	if (!Ghost) return;
	APlayerController* PC = Cast<APlayerController>(Cast<APawn>(GetOwner())->GetController());
	if (!PC) return;
	FVector Loc; FRotator Rot; PC->GetPlayerViewPoint(Loc, Rot);
	FHitResult Hit; FCollisionQueryParams Q; Q.AddIgnoredActor(GetOwner()); Q.AddIgnoredActor(Ghost);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Loc, Loc + Rot.Vector() * MaxRange, ECC_Visibility, Q))
	{
		FVector P = Hit.ImpactPoint;
		P.X = FMath::GridSnap(P.X, GridSize); P.Y = FMath::GridSnap(P.Y, GridSize);
		Ghost->SetActorLocation(P);
		// Valid if the surface is mostly flat and we can pay.
		const bool bFlat = Hit.ImpactNormal.Z > 0.9f;
		ADomainManager* D = FindDomain();
		bValid = bFlat && D && D->CanAfford(Current->Cost);
		Ghost->SetGhost(bValid);
	}
	else bValid = false;
}

bool UBuildPlacementComponent::ConfirmBuild()
{
	ADomainManager* D = FindDomain();
	if (!Ghost || !bValid || !D || !D->Spend(Current->Cost)) return false;
	ABuildingActor* Placed = GetWorld()->SpawnActor<ABuildingActor>(BuildingClass, Ghost->GetActorTransform());
	if (Placed) { Placed->Init(Current); D->RegisterBuilding(Placed); }
	return Placed != nullptr; // stay in build mode so the player can place several
}
