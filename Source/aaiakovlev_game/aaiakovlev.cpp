// Fill out your copyright notice in the Description page of Project Settings.


#include "aaiakovlev.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "GasLantern.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
Aaaiakovlev::Aaaiakovlev()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    static ConstructorHelpers::FObjectFinder<UInputAction> Action(TEXT("/Game/HW3/IA_Lantern"));
    LanternAction = Action.Object;

}

// Called when the game starts or when spawned
void Aaaiakovlev::BeginPlay()
{
	Super::BeginPlay();
	DefaultWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
    FActorSpawnParameters Params;
    Params.Owner = this;
    Lantern = GetWorld()->SpawnActor<AGasLantern>(AGasLantern::StaticClass(), GetActorTransform(), Params);
    if (Lantern)
        Lantern->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("hand_l"));
}

// Called every frame
void Aaaiakovlev::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    const double Now = GetWorld()->GetTimeSeconds();
    if (bIsSprinting && GetCharacterMovement()->IsMovingOnGround()
        && GetVelocity().SizeSquared2D() > FMath::Square(120.f) && Now - LastFootstepTime >= 0.45)
    {
        LastFootstepLocation = GetActorLocation();
        LastFootstepTime = Now;
    }

}

// Called to bind functionality to input
void Aaaiakovlev::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* Input =
        Cast<UEnhancedInputComponent>(PlayerInputComponent);

    if (!Input)
    {
        return;
    }

    if (LanternAction)
        Input->BindAction(LanternAction, ETriggerEvent::Started, this, &Aaaiakovlev::ToggleLantern);

    if (SprintAction)
    {
        Input->BindAction(
            SprintAction, ETriggerEvent::Started,
            this, &Aaaiakovlev::StartSprint);

        Input->BindAction(
            SprintAction, ETriggerEvent::Completed,
            this, &Aaaiakovlev::StopSprint);

        Input->BindAction(
            SprintAction, ETriggerEvent::Canceled,
            this, &Aaaiakovlev::StopSprint);
    }

    if (InteractAction)
    {
        Input->BindAction(
            InteractAction, ETriggerEvent::Started,
            this, &Aaaiakovlev::Interact);
    }
}


void Aaaiakovlev::StartSprint()
{
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void Aaaiakovlev::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
}

void Aaaiakovlev::Interact()
{
    OnInteraction.Broadcast();
}

void Aaaiakovlev::ToggleLantern()
{
    if (Lantern) Lantern->Toggle();
}
void Aaaiakovlev::EndPlay(const EEndPlayReason::Type Reason)
{
    if (IsValid(Lantern)) Lantern->Destroy();
    Super::EndPlay(Reason);
}
