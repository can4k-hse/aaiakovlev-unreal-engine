#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Campfire.generated.h"

class Aaaiakovlev;
class UCapsuleComponent;

UCLASS()
class AAIAKOVLEV_GAME_API ACampfire : public AActor
{
    GENERATED_BODY()

public:
    ACampfire();
    static bool Shelters(const AActor& Actor);
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<UCapsuleComponent> Zone;
    UFUNCTION() void Enter(AActor* Self, AActor* Other);
    UFUNCTION() void Leave(AActor* Self, AActor* Other);
    UFUNCTION() void RefillNearbyLantern();
    TWeakObjectPtr<Aaaiakovlev> Visitor;
};
