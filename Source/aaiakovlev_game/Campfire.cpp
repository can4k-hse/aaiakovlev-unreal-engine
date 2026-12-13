#include "Campfire.h"
#include "GasLantern.h"
#include "NightHUD.h"
#include "GameFramework/PlayerController.h"
#include "aaiakovlev.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "NavAreas/NavArea_Null.h"
#include "UObject/ConstructorHelpers.h"

ACampfire::ACampfire()
{
    Zone = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Firelight"));
    SetRootComponent(Zone);
    Zone->InitCapsuleSize(235.f,320.f);
    Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Zone->SetCollisionObjectType(ECC_WorldDynamic);
    Zone->SetCollisionResponseToAllChannels(ECR_Ignore);
    Zone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Zone->bDynamicObstacle = true;
    Zone->SetAreaClassOverride(UNavArea_Null::StaticClass());
    Zone->SetCanEverAffectNavigation(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Wood(TEXT("/Engine/BasicShapes/Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Glow(TEXT("/Game/HW3/M_LampGlow"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Dark(TEXT("/Game/HW3/M_LampMetal"));
    for (int32 Index = 0; Index < 3; ++Index)
    {
        auto* Log = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Log%d"),Index));
        Log->SetupAttachment(Zone);
        Log->SetStaticMesh(Wood.Object);
        Log->SetMaterial(0,Dark.Object);
        Log->SetRelativeScale3D({.13,.13,.8});
        Log->SetRelativeRotation(FRotator(90,60*Index,0));
        Log->SetRelativeLocation({0,0,9.0+2*Index});
        Log->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        auto* Flame = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Flame%d"),Index));
        Flame->SetupAttachment(Zone);
        Flame->SetStaticMesh(Cone.Object);
        Flame->SetMaterial(0,Glow.Object);
        Flame->SetRelativeScale3D({.28,.27,.39+.12*Index});
        Flame->SetRelativeRotation(FRotator(8,120*Index,0));
        Flame->SetRelativeLocation({9.0*(Index-1),Index==1 ? 7.0 : -3.0,28.0+5*Index});
        Flame->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Flame->SetCastShadow(false);
    }
    auto* Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("FireLightSource"));
    Light->SetupAttachment(Zone);
    Light->SetRelativeLocation({0,0,55});
    Light->SetIntensityUnits(ELightUnits::Candelas);
    Light->SetIntensity(300.f);
    Light->SetAttenuationRadius(235.f);
    Light->SetLightColor(FLinearColor(1.f,.43f,.12f));
}
void ACampfire::BeginPlay()
{
    Super::BeginPlay();
    OnActorBeginOverlap.AddDynamic(this,&ACampfire::Enter);
    OnActorEndOverlap.AddDynamic(this,&ACampfire::Leave);
    TArray<AActor*> Nearby;
    GetOverlappingActors(Nearby,Aaaiakovlev::StaticClass());
    for (AActor* Other : Nearby) Enter(this, Other);
}
void ACampfire::Enter(AActor* Self, AActor* Other)
{
    if (auto* Player = Cast<Aaaiakovlev>(Other))
    {
        Visitor = Player;
        Player->OnInteraction.AddUniqueDynamic(this,&ACampfire::RefillNearbyLantern);
    }
}
void ACampfire::Leave(AActor* Self, AActor* Other)
{
    if (Visitor.IsValid() && Visitor.Get()==Other)
    {
        Visitor->OnInteraction.RemoveDynamic(this,&ACampfire::RefillNearbyLantern);
        Visitor.Reset();
    }
}
void ACampfire::RefillNearbyLantern()
{
    if (Visitor.IsValid() && Visitor->Lantern &&
        FVector::DistSquared2D(Visitor->GetActorLocation(),GetActorLocation()) <= FMath::Square(160.f))
    {
        Visitor->Lantern->Refill();
        if (auto* PC = Cast<APlayerController>(Visitor->GetController()))
            if (auto* HUD = Cast<ANightHUD>(PC->GetHUD())) HUD->ShowRefillNotice();
    }
}
bool ACampfire::Shelters(const AActor& Actor)
{
    TArray<AActor*> Fires;
    Actor.GetOverlappingActors(Fires,StaticClass());
    return !Fires.IsEmpty();
}
