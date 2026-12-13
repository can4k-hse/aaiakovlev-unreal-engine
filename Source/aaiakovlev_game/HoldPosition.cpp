#include "HoldPosition.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UHoldPosition::UHoldPosition()
{
    NodeName = TEXT("Hold position in the light");
}

EBTNodeResult::Type UHoldPosition::ExecuteTask(UBehaviorTreeComponent& Tree, uint8* Memory)
{
    auto* AI = Tree.GetAIOwner();
    auto* Guard = AI ? Cast<ACharacter>(AI->GetPawn()) : nullptr;
    if (!Guard) return EBTNodeResult::Failed;
    AI->StopMovement();
    Guard->GetCharacterMovement()->StopMovementImmediately();
    // The blackboard decorator aborts this task when the light no longer holds the guard.
    return EBTNodeResult::InProgress;
}
