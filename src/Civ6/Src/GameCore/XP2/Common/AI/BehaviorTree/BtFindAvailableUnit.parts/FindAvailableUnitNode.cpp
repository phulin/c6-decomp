#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/FindUnitsEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
