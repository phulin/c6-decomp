#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/AI/BehaviorTree/OperationGarrisonCityNode.cpp.h"
#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f62b0
ACTION_STATE OperationGarrisonCityNode::Update(NodeData &, const GameCore::Player::Instance & owner,
                                                BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() <= 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f6360
void OperationGarrisonCityNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &,
                                        GameCore::Player::Instance & player) {
    int combatStrengthAtCity = 0;
    int rangedStrengthAtCity = 0;
    int bestStrengthThatCanGetToCity = 0;
    int bestRangedStrengthThatCanGetToCity = 0;
    GameCore::Unit::Instance * garrisonedUnit = nullptr;
    GameCore::Unit::Instance * unitToMove = nullptr;

    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    GameCore::PlotCoord target(op->GetTargetPoint());

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    for (const unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit->GetLocation() == target) {
            garrisonedUnit = unit;
            combatStrengthAtCity = unit->GetCombat(false);
            rangedStrengthAtCity = std::max(unit->GetRangedCombat(), unit->GetBombardCombat() - 5);
            continue;
        }

        if (!unit->GetAiPlanner()) continue;
        if (!unit->GetAiPlanner()->CanReach(target, 1, false, 0, nullptr)) continue;

        if (unit->GetRangedCombat() > bestRangedStrengthThatCanGetToCity &&
            unit->GetRangedCombat() > rangedStrengthAtCity) {
            bestRangedStrengthThatCanGetToCity = unit->GetRangedCombat();
            unitToMove = unit;
        } else if (unit->GetBombardCombat() - 5 > bestRangedStrengthThatCanGetToCity &&
                   rangedStrengthAtCity == 0) {
            bestRangedStrengthThatCanGetToCity = unit->GetBombardCombat() - 5;
            unitToMove = unit;
        }

        if (unit->GetCombat(false) > bestStrengthThatCanGetToCity &&
            unit->GetCombat(false) > combatStrengthAtCity) {
            bestStrengthThatCanGetToCity = unit->GetCombat(false);
            if (!unitToMove && bestRangedStrengthThatCanGetToCity == 0 && rangedStrengthAtCity == 0)
                unitToMove = unit;
        }
    }

    bool fortifyCity = true;
    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        if (team.GetStrengthAdvantage() > 10) fortifyCity = false;
    }

    if (!garrisonedUnit) {
        const GameCore::Map::ComponentIDFixedVector & plotUnits = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(target, 0u);
        for (const GameCore::Player::ComponentID & unitId : plotUnits) {
            GameCore::Unit::Instance * unit = GameCore::Unit::CManager::EditUnit(unitId);
            if (unit && (unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(0) ||
                unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(3))) {
                garrisonedUnit = unit;
                break;
            }
        }
    }

    if (garrisonedUnit) {
        garrisonedUnit->SetProcessedTurn(true);
        if (rangedStrengthAtCity >= bestRangedStrengthThatCanGetToCity &&
            (rangedStrengthAtCity > 0 || combatStrengthAtCity >= bestStrengthThatCanGetToCity)) {
            unitToMove = nullptr;
        }
        if (!unitToMove) {
            if (!garrisonedUnit->GetRange() && fortifyCity) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    garrisonedUnit, GameCore::Unit::Operations::Fortify::MakeRequest(),
                    GameCore::Unit::Operations::USE_REQUEST);
                garrisonedUnit->FinishMoves();
            }
            garrisonedUnit->SetAIType(static_cast<GameCore::UnitAITypes>(4));
        } else {
            unitToMove->SetProcessedTurn(true);
            GameCore::PlotCoord approach;
            unitToMove->GetAiPlanner()->CanReach(target, 1, true, 1, &approach);
            if (approach.IsValid() && approach != unitToMove->GetLocation()) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unitToMove, GameCore::Unit::Operations::MoveTo::MakeRequest(approach.x, approach.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                unitToMove, GameCore::Unit::Operations::SwapUnits::MakeRequest(target.x, target.y, 0),
                GameCore::Unit::Operations::USE_REQUEST);
            if (unitToMove->GetLocation() == target) unitToMove->FinishMoves();
            unitToMove->SetAIType(static_cast<GameCore::UnitAITypes>(4));
            garrisonedUnit->SetAIType(GameCore::AI::UnitProduction::DefaultUnitAi(garrisonedUnit->GetType()));
        }
    } else if (unitToMove) {
        unitToMove->SetProcessedTurn(true);
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(target, unitToMove->GetLocationLayer());
        if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(unitToMove, plotUnits, false)) return;

        GameCore::Unit::Operations::Manager::Edit().Add(
            unitToMove, GameCore::Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
            GameCore::Unit::Operations::USE_REQUEST);
        if (unitToMove->GetLocation() == target && !unitToMove->GetRangedCombat()) unitToMove->FinishMoves();
    }
}

} // namespace GameCore::AI::BehaviorTree
