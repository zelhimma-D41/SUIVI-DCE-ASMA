#include "BlackLeafCharacter.h"
#include "BuildPlacementComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "DrawDebugHelpers.h"

ABlackLeafCharacter::ABlackLeafCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0, 540, 0);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	Boom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Boom"));
	Boom->SetupAttachment(RootComponent);
	Boom->TargetArmLength = 400.f;
	Boom->SocketOffset = FVector(0, 60, 60);
	Boom->bUsePawnControlRotation = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Boom, USpringArmComponent::SocketName);
	Builder = CreateDefaultSubobject<UBuildPlacementComponent>(TEXT("Builder"));
}

void ABlackLeafCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
		if (auto* Sub = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
			if (Mapping) Sub->AddMappingContext(Mapping, 0);
}

void ABlackLeafCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	auto* E = Cast<UEnhancedInputComponent>(Input);
	if (!E) return;
	E->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABlackLeafCharacter::Move);
	E->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABlackLeafCharacter::Look);
	E->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	E->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	E->BindAction(SprintAction, ETriggerEvent::Started, this, &ABlackLeafCharacter::SprintOn);
	E->BindAction(SprintAction, ETriggerEvent::Completed, this, &ABlackLeafCharacter::SprintOff);
	E->BindAction(InteractAction, ETriggerEvent::Started, this, &ABlackLeafCharacter::Interact);
	E->BindAction(BuildToggleAction, ETriggerEvent::Started, this, &ABlackLeafCharacter::CycleBuild);
	E->BindAction(ConfirmAction, ETriggerEvent::Started, this, &ABlackLeafCharacter::Confirm);
	E->BindAction(RotateAction, ETriggerEvent::Triggered, this, &ABlackLeafCharacter::Rotate);
}

void ABlackLeafCharacter::Move(const FInputActionValue& V)
{
	const FVector2D M = V.Get<FVector2D>();
	const FRotator Yaw(0, GetControlRotation().Yaw, 0);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), M.Y);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), M.X);
}

void ABlackLeafCharacter::Look(const FInputActionValue& V)
{
	const FVector2D L = V.Get<FVector2D>();
	AddControllerYawInput(L.X); AddControllerPitchInput(L.Y);
}

void ABlackLeafCharacter::Interact()
{
	// Hook: trace forward and call an interface on the hit actor (villager dialogue, harvest, envoy). Next milestone.
	FHitResult Hit; const FVector S = Camera->GetComponentLocation(), E = S + Camera->GetForwardVector() * (InteractRange + Boom->TargetArmLength);
	FCollisionQueryParams Q; Q.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, S, E, ECC_Visibility, Q))
		UE_LOG(LogTemp, Log, TEXT("Interact: %s"), *GetNameSafe(Hit.GetActor()));
}

void ABlackLeafCharacter::CycleBuild()
{
	if (Buildable.Num() == 0) return;
	++BuildIndex;
	if (BuildIndex >= Buildable.Num()) { BuildIndex = -1; Builder->CancelBuild(); return; }
	Builder->BeginBuild(Buildable[BuildIndex]);
}

void ABlackLeafCharacter::Confirm() { if (Builder->IsBuilding()) Builder->ConfirmBuild(); }
void ABlackLeafCharacter::Rotate(const FInputActionValue& V) { Builder->RotateGhost(V.Get<float>() * 15.f); }
