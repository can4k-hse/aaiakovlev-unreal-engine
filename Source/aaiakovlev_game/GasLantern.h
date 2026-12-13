#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GasLantern.generated.h"

class UMaterialInstanceDynamic;
class USpotLightComponent;
class UStaticMeshComponent;

UCLASS()
class AAIAKOVLEV_GAME_API AGasLantern : public AActor
{
    GENERATED_BODY()

public:
    AGasLantern();
    virtual void Tick(float DeltaSeconds) override;
    void Toggle();
    void Refill();
    bool IsLit() const;
    bool Illuminates(const AActor& Target) const;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY() TObjectPtr<USceneComponent> Hinge;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Mantle;
    UPROPERTY() TObjectPtr<USpotLightComponent> Beam;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> Glow;
    static constexpr float Capacity = 60.f;
    float Fuel = Capacity;
    float Opening = 0.f;
    bool bOpen = false;
};
