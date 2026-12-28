#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.inl"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "FixedPointT.inl"
#include "au/GameCore/AI/BehaviorTree/FindAvailableUnitNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5500
ACTION_STATE FindAvailableUnitNode::Update(
    NodeData & data, ACTION_STATE, bool,
    const Player::Instance & owner, BehaviorTree & currentTree) {
    FindUnitsData & myData = data.FindUnits;
    UnitPriorityList * neededUnits = myData.NeededUnits.Get();
    bool getUpgradeableUnits = myData.UpgradeableUnits.Get()
        ? *myData.UpgradeableUnits.Get()
        : false;
    UnitTypes explicitUnitType = static_cast<UnitTypes>(-1);

    if (myData.UnitTypeName.Get() &&
        Definitions::GetUnitDefinitions().Find(
            Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))) {
        explicitUnitType = static_cast<UnitTypes>(
            Definitions::GetUnitDefinitions().Find(
                Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))->GetCollectionIndex());
    }

    if (neededUnits == nullptr && getUpgradeableUnits == false && explicitUnitType == UnitTypes(-1))
        return ACTION_STATE::BT_ERROR;

    if (neededUnits != nullptr && explicitUnitType != UnitTypes(-1) && neededUnits->size() == 0) {
        neededUnits->push_back(BehaviorTreePriority<UnitTypes>(
            explicitUnitType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
    }

    GameCore::PlotCoord goal = myData.GoalLocation.Get()
        ? *myData.GoalLocation.Get()
        : GameCore::PlotCoord();
    Operation::Operation * op = currentTree.EditOperation();

    if ((neededUnits == nullptr || neededUnits->size() == 0) &&
        getUpgradeableUnits == false && explicitUnitType == UnitTypes(-1)) {
        if (myData.LocatedUnits.Get()) myData.LocatedUnits.Get()->clear();
        return ACTION_STATE::BT_SUCCESS;
    }

    IdList ownedUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);
    bool foundUnit = false;

    for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;

        if (neededUnits != nullptr) {
            for (UnitPriorityList::const_iterator unitIt = neededUnits->begin();
                 unitIt != neededUnits->end(); ++unitIt) {
                if (unitIt->Item == unit->GetType()) {
                    if (myData.LocatedUnits.Get()) {
                        myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                            unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                    foundUnit = true;
                }
            }
        }

        if (unit->GetType() == explicitUnitType) {
            if (myData.LocatedUnits.Get()) {
                myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                    unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
            foundUnit = true;
        }

        if (getUpgradeableUnits && Unit::Upgrade::Manager::Get().CanUpgrade(unit, true, nullptr)) {
            foundUnit = true;
        }
    }

    UnitPriorityList listCopy = neededUnits != nullptr ? *neededUnits : UnitPriorityList();
    FindUnitsEvaluator evaluator(listCopy, goal, getUpgradeableUnits);
    if (!foundUnit || getUpgradeableUnits) {
        Control::ControlPriority myPriority = currentTree.GetRecruitPriority();
        owner.GetAiControlManager().RecruitUnits(
            myPriority, currentTree.GetControlId(), &evaluator,
            currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);

        for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
            Unit::Instance * unit = owner.GetUnits().Find(*it);
            if (!unit) continue;

            if (op) op->AssignToTeam(unit, 0);

            if (neededUnits != nullptr) {
                for (UnitPriorityList::const_iterator unitIt = neededUnits->begin();
                     unitIt != neededUnits->end(); ++unitIt) {
                    if (unitIt->Item == unit->GetType()) {
                        if (myData.LocatedUnits.Get()) {
                            myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                                unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                        }
                        foundUnit = true;
                    }
                }
            }

            if (unit->GetType() == explicitUnitType) {
                if (myData.LocatedUnits.Get()) {
                    myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                        unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                }
                foundUnit = true;
            }

            if (getUpgradeableUnits && ownedUnits.size() != 0) {
                foundUnit = true;
            }
        }
    }

    if (foundUnit) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
