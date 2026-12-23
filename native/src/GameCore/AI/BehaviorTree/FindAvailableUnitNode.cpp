#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/PlotCoord.hpp"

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

    if (myData.UnitTypeName.Get()) {
        if (Definitions::GetUnitDefinitions().Find(
                Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))) {
            explicitUnitType = static_cast<UnitTypes>(
                Definitions::GetUnitDefinitions().Find(
                    Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))->GetCollectionIndex());
        }
    }

    bool hasNeededUnits;
    if (neededUnits) {
        hasNeededUnits = true;
        if (explicitUnitType == static_cast<UnitTypes>(-1)) {
            if (neededUnits->size() == 0) {
                neededUnits->push_back(BehaviorTreePriority<UnitTypes>(
                    explicitUnitType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
        }
    } else {
        hasNeededUnits = false;
        if (explicitUnitType == static_cast<UnitTypes>(-1)) {
            if (!getUpgradeableUnits) {
                return ACTION_STATE::BT_ERROR;
            }
        }
    }

    GameCore::PlotCoord goal = myData.GoalLocation.Get()
        ? *myData.GoalLocation.Get()
        : GameCore::PlotCoord();
    Operation::Operation * op = currentTree.EditOperation();

    if (hasNeededUnits) {
        if (neededUnits->size() == 0) {
            if (explicitUnitType == static_cast<UnitTypes>(-1)) {
                if (!getUpgradeableUnits) {
                    if (Types::Vector<BehaviorTreePriority<unsigned int>,
                            Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                            myData.LocatedUnits.Get()) {
                        locatedUnits->clear();
                    }
                    return ACTION_STATE::BT_SUCCESS;
                }
            }
        }
    } else {
        if (explicitUnitType == static_cast<UnitTypes>(-1)) {
            if (!getUpgradeableUnits) {
                if (Types::Vector<BehaviorTreePriority<unsigned int>,
                        Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                        myData.LocatedUnits.Get()) {
                    locatedUnits->clear();
                }
                return ACTION_STATE::BT_SUCCESS;
            }
        }
    }

    IdList ownedUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);
    bool foundUnit = false;

    for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;

        if (hasNeededUnits) {
            for (UnitPriorityList::iterator unitIt = neededUnits->begin();
                 unitIt != neededUnits->end(); ++unitIt) {
                if (unitIt->Item != unit->GetType()) continue;
                Types::Vector<BehaviorTreePriority<unsigned int>,
                    Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                    myData.LocatedUnits.Get();
                foundUnit = true;
                if (locatedUnits) {
                    myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                        unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                }
            }
        }

        if (unit->GetType() == explicitUnitType) {
            Types::Vector<BehaviorTreePriority<unsigned int>,
                Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                myData.LocatedUnits.Get();
            foundUnit = true;
            if (locatedUnits) {
                myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                    unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
        }

        if (getUpgradeableUnits && Unit::Upgrade::Manager::Get().CanUpgrade(unit, true, nullptr)) {
            foundUnit = true;
        }
    }

    UnitPriorityList listCopy = hasNeededUnits ? *neededUnits : UnitPriorityList();
    FindUnitsEvaluator evaluator(listCopy, goal, getUpgradeableUnits);
    if (!foundUnit || getUpgradeableUnits) {
        owner.GetAiControlManager().RecruitUnits(
            currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
            currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);

        for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
            Unit::Instance * unit = owner.GetUnits().Find(*it);
            if (!unit) continue;

            if (op) op->AssignToTeam(unit, 0);

            if (hasNeededUnits) {
                for (UnitPriorityList::iterator unitIt = neededUnits->begin();
                     unitIt != neededUnits->end(); ++unitIt) {
                    if (unitIt->Item != unit->GetType()) continue;
                    Types::Vector<BehaviorTreePriority<unsigned int>,
                        Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                        myData.LocatedUnits.Get();
                    foundUnit = true;
                    if (locatedUnits) {
                        myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                            unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                }
            }

            if (unit->GetType() == explicitUnitType) {
                Types::Vector<BehaviorTreePriority<unsigned int>,
                    Types::LinearAlloc::Default<1, 0> > * locatedUnits =
                    myData.LocatedUnits.Get();
                foundUnit = true;
                if (locatedUnits) {
                    myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                        unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                }
            }

            if (getUpgradeableUnits && ownedUnits.size() != 0) {
                foundUnit = true;
            }
        }
    }

    return foundUnit ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
