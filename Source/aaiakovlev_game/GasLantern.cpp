#include "GasLantern.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AGasLantern::AGasLantern()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Grip")));
    RootComponent->SetUsingAbsoluteRotation(true);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Metal(TEXT("/Game/HW3/M_LampMetal"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Fire(TEXT("/Game/HW3/M_LampGlow"));
    auto Part = [&](FName Name, USceneComponent* Parent, UStaticMesh* Shape,
                    FVector Position, FVector Scale, UMaterialInterface* Material)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Mesh->SetupAttachment(Parent);
        Mesh->SetStaticMesh(Shape);
        Mesh->SetRelativeLocation(Position);
        Mesh->SetRelativeScale3D(Scale);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetMaterial(0, Material);
        return Mesh;
    };
    Part(TEXT("Handle"), RootComponent, Cylinder.Object, {0,0,-4}, {.035,.035,.10}, Metal.Object);
    Part(TEXT("Lid"), RootComponent, Cylinder.Object, {0,0,-10}, {.18,.18,.04}, Metal.Object);
    Part(TEXT("GasTank"), RootComponent, Cylinder.Object, {0,0,-26}, {.18,.18,.10}, Metal.Object);
    Part(TEXT("Reflector"), RootComponent, Cube.Object, {-5,0,-16}, {.07,.15,.13}, Metal.Object);
    Part(TEXT("LeftWall"), RootComponent, Cube.Object, {0,-7,-16}, {.14,.02,.13}, Metal.Object);
    Part(TEXT("RightWall"), RootComponent, Cube.Object, {0,7,-16}, {.14,.02,.13}, Metal.Object);
    Mantle = Part(TEXT("Mantle"), RootComponent, Cylinder.Object, {1,0,-16}, {.055,.055,.10}, Fire.Object);
    Mantle->SetCastShadow(false);
    Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("ShutterHinge"));
    Hinge->SetupAttachment(RootComponent);
    Hinge->SetRelativeLocation({7,-7,-16});
    Part(TEXT("Shutter"), Hinge, Cube.Object, {0,7,0}, {.015,.15,.13}, Metal.Object);

    Beam = CreateDefaultSubobject<USpotLightComponent>(TEXT("LanternBeam"));
    Beam->SetupAttachment(RootComponent);
    Beam->SetRelativeLocation({10,0,-16});
    Beam->SetIntensityUnits(ELightUnits::Candelas);
    Beam->SetLightColor(FLinearColor(1.f,.62f,.28f));
    Beam->SetVisibility(false);
}
void AGasLantern::BeginPlay()
{
    Super::BeginPlay();
    Glow = Mantle->CreateDynamicMaterialInstance(0);
    if (Glow) Glow->SetScalarParameterValue(TEXT("Glow"), .15f);
}
void AGasLantern::Toggle()
{
    bOpen = Fuel > 0.f && !bOpen;
}
void AGasLantern::Refill()
{
    Fuel = Capacity;
}
bool AGasLantern::IsLit() const
{
    return Fuel > 0.f && Opening > .05f;
}
void AGasLantern::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (const APawn* Holder = Cast<APawn>(GetOwner()))
        SetActorRotation(Holder->GetBaseAimRotation());
    if (bOpen)
    {
        Fuel = FMath::Max(0.f, Fuel - DeltaSeconds);
        if (Fuel == 0.f) bOpen = false;
    }
    Opening = FMath::FInterpConstantTo(Opening, bOpen ? 1.f : 0.f, DeltaSeconds, 4.f);
    Hinge->SetRelativeRotation(FRotator(0,-95.f * Opening,0));
    const float Fraction = Fuel / Capacity;
    Beam->SetVisibility(IsLit());
    Beam->SetAttenuationRadius(FMath::Lerp(180.f,600.f,Fraction));
    Beam->SetIntensity(Opening * FMath::Lerp(15.f,850.f,Fraction));
    Beam->SetOuterConeAngle(FMath::Lerp(4.f,35.f,Opening));
    Beam->SetInnerConeAngle(Beam->OuterConeAngle * .55f);
    if (Glow) Glow->SetScalarParameterValue(TEXT("Glow"), Fuel > 0.f ? .15f + 5.f * Opening * Fraction : 0.f);
}
bool AGasLantern::Illuminates(const AActor& Target) const
{
    if (!IsLit()) return false;
    const FVector Origin = Beam->GetComponentLocation();
    const FVector Offset = Target.GetActorLocation() - Origin;
    if (Offset.SizeSquared() > FMath::Square(Beam->AttenuationRadius) ||
        FVector::DotProduct(Beam->GetForwardVector(), Offset.GetSafeNormal()) <
        FMath::Cos(FMath::DegreesToRadians(Beam->OuterConeAngle))) return false;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(LanternBeam), false, GetOwner());
    Query.AddIgnoredActor(this);
    Query.AddIgnoredActor(&Target);
    return !GetWorld()->LineTraceTestByChannel(Origin, Target.GetActorLocation(), ECC_Visibility, Query);
}
