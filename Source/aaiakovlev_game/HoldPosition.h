#pragma once

#include "BehaviorTree/BTTaskNode.h"
#include "HoldPosition.generated.h"

UCLASS()
class AAIAKOVLEV_GAME_API UHoldPosition : public UBTTaskNode
{
    GENERATED_BODY()
public:
    UHoldPosition();
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& Tree, uint8* Memory) override;
};
