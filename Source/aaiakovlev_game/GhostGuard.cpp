#include "GhostGuard.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AGhostGuard::AGhostGuard()
{
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Game/HW3/M_Ghost"));
    GhostMaterial = Material.Object;
}
void AGhostGuard::BeginPlay()
{
    Super::BeginPlay();
    if (GhostMaterial)
    {
        Surface = UMaterialInstanceDynamic::Create(GhostMaterial, this);
        for (int32 Slot = 0; Slot < GetMesh()->GetNumMaterials(); ++Slot)
            GetMesh()->SetMaterial(Slot, Surface);
    }
}
void AGhostGuard::ApplyLanternDamage(float Seconds)
{
    if (Health <= 0.f) return;
    Health = FMath::Max(0.f, Health - 25.f * Seconds);
    if (Surface) Surface->SetScalarParameterValue(TEXT("Wound"), 1.f - Health / 100.f);
    if (Health == 0.f)
    {
        if (auto* AI = Cast<AAIController>(GetController()))
        {
            AI->StopMovement();
            if (AI->GetBrainComponent()) AI->GetBrainComponent()->StopLogic(TEXT("Banished"));
        }
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        SetActorTickEnabled(true);
    }
}
void AGhostGuard::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Health > 0.f) return;
    DissolveTime += DeltaSeconds;
    if (Surface) Surface->SetScalarParameterValue(TEXT("Dissolve"), FMath::Lerp(-.1f, 1.1f, FMath::Min(1.f,DissolveTime)));
    if (DissolveTime >= 1.f) Destroy();
}
