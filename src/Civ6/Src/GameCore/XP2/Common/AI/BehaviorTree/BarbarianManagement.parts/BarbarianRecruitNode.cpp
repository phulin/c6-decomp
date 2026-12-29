#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.parts/BarbarianRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
