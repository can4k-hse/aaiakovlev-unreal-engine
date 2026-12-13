#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GhostGuard.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;

UCLASS()
class AAIAKOVLEV_GAME_API AGhostGuard : public ACharacter
{
    GENERATED_BODY()

public:
    AGhostGuard();
    void ApplyLanternDamage(float Seconds);
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<UMaterialInterface> GhostMaterial;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> Surface;
    float Health = 100.f;
    float DissolveTime = 0.f;
};
