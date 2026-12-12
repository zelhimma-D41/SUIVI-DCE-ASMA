#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputActionValue.h"
#include "BlackLeafCharacter.generated.h"

class USpringArmComponent; class UCameraComponent; class UInputMappingContext; class UInputAction;
class UBuildPlacementComponent; class UBuildingData;

UCLASS()
class THEBLACKLEAF_API ABlackLeafCharacter : public ACharacter
{
	GENERATED_BODY()
public:
	ABlackLeafCharacter();

	UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Boom;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBuildPlacementComponent> Builder;

	// Assign these in the Blueprint child (BP_BlackLeafCharacter).
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputMappingContext> Mapping;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> SprintAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> InteractAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> BuildToggleAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> ConfirmAction;
	UPROPERTY(EditAnywhere, Category="Input") TObjectPtr<UInputAction> RotateAction;

	/** Buildings the hero knows how to place. Cycle with the Build Toggle action. */
	UPROPERTY(EditAnywhere, Category="Build") TArray<TObjectPtr<UBuildingData>> Buildable;
	UPROPERTY(EditAnywhere, Category="Movement") float WalkSpeed = 450.f;
	UPROPERTY(EditAnywhere, Category="Movement") float SprintSpeed = 750.f;
	UPROPERTY(EditAnywhere, Category="Interact") float InteractRange = 250.f;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
	void Move(const FInputActionValue& V);
	void Look(const FInputActionValue& V);
	void SprintOn()  { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
	void SprintOff() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
	void Interact();
	void CycleBuild();
	void Confirm();
	void Rotate(const FInputActionValue& V);
	int32 BuildIndex = -1;
};
