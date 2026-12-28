#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/BarbarianRecruitNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b2ac0
ACTION_STATE BarbarianRecruitNode::Update(
    NodeData & data, ACTION_STATE, bool,
    const Player::Instance & owner, BehaviorTree & currentTree) {
    BarbarianRecruitData & myData = data.BarbarianRecruit;
    if (!myData.TribeNumber.Get()) return ACTION_STATE::BT_ERROR;

    uint numMeleeNeeded = 0;
    if (myData.NumMelee.Get()) numMeleeNeeded = *myData.NumMelee.Get();
    uint numRangedNeeded = myData.NumRanged.Get() ? *myData.NumRanged.Get() : 0;
    uint numSiegeNeeded = myData.NumSiege.Get() ? *myData.NumSiege.Get() : 0;
    uint numSupportNeeded = myData.NumSupport.Get() ? *myData.NumSupport.Get() : 0;

    Barbarian::Manager & barbarians = Barbarian::Manager::Edit();
    barbarians.AdjustForceNeeded(
        *myData.TribeNumber.Get(), numMeleeNeeded, numRangedNeeded, numSiegeNeeded, numSupportNeeded,
        currentTree.GetTrigger().Handicap,
        myData.RaidingParty.Get() != nullptr && *myData.RaidingParty.Get());

    const Definition::BarbarianAttackForce * const & attackForceDef =
        barbarians.GetAttackForceForTribe(
            *myData.TribeNumber.Get(), currentTree.GetTrigger().Handicap,
            myData.RaidingParty.Get() != nullptr && *myData.RaidingParty.Get());
    BarbarianRecruiter recruiter(
        *myData.TribeNumber.Get(), numMeleeNeeded, numRangedNeeded, numSiegeNeeded,
        numSupportNeeded, attackForceDef);

    owner.GetAiControlManager().RecruitUnits(
        currentTree.GetRecruitPriority(), currentTree.GetControlId(), &recruiter, 0, false);

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) {
        Operation::Operation * op = currentTree.EditOperation();
        if (op) {
            for (uint & unitId : myUnits) {
                op->AssignToTeam(owner.GetUnits().Find(unitId), 0);
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    } else {
        barbarians.SetNeededSpawns(*myData.TribeNumber.Get(), recruiter.GetNeededUnitTags());
        return ACTION_STATE::BT_RUNNING;
    }
}

} // namespace GameCore::AI::BehaviorTree
