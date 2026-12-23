#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/UnitAITypes.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f62b0
ACTION_STATE OperationGarrisonCityNode::Update(NodeData &, const GameCore::Player::Instance & owner,
                                                BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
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
            const int rangedStrength = unit->GetRangedCombat();
            const int bombardStrength = unit->GetBombardCombat() - 5;
            rangedStrengthAtCity = rangedStrength >= bombardStrength ? rangedStrength : bombardStrength;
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
        const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
        const GameCore::Map::ComponentIDFixedVector & plotUnits = map->GetUnits().GetUnits(target, 0u);
        for (const GameCore::Player::ComponentID & unitId : plotUnits) {
            GameCore::Unit::Instance * unit = GameCore::Unit::CManager::EditUnit(unitId);
            if (!unit) continue;
            if (unit->GetFormationClass() == GameCore::FormationClassTypes{0} ||
                unit->GetFormationClass() == GameCore::FormationClassTypes{3}) {
                garrisonedUnit = unit;
                break;
            }
        }
    }

    if (!garrisonedUnit) {
        if (!unitToMove) return;
        unitToMove->SetProcessedTurn(true);
        const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            map->GetUnits().GetUnits(target, unitToMove->GetLocationLayer());
        if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(unitToMove, plotUnits, false)) return;

        GameCore::Unit::Operations::Manager::Edit().Add(
            unitToMove, GameCore::Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
            GameCore::Unit::Operations::USE_REQUEST);
        if (unitToMove->GetLocation() == target && !unitToMove->GetRangedCombat()) unitToMove->FinishMoves();
        return;
    }

    garrisonedUnit->SetProcessedTurn(true);
    bool replaceGarrison = false;
    if (rangedStrengthAtCity < bestRangedStrengthThatCanGetToCity) {
        replaceGarrison = unitToMove != nullptr;
    } else if (unitToMove && rangedStrengthAtCity <= 0 &&
               combatStrengthAtCity < bestStrengthThatCanGetToCity) {
        replaceGarrison = true;
    }
    if (replaceGarrison) {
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
        unitToMove->SetAIType(GameCore::UnitAITypes{4});
        garrisonedUnit->SetAIType(GameCore::AI::UnitProduction::DefaultUnitAi(garrisonedUnit->GetType()));
        return;
    }

    if (!garrisonedUnit->GetRange() && fortifyCity) {
        GameCore::Unit::Operations::Manager::Edit().Add(
            garrisonedUnit, GameCore::Unit::Operations::Fortify::MakeRequest(),
            GameCore::Unit::Operations::USE_REQUEST);
        garrisonedUnit->FinishMoves();
    }
    garrisonedUnit->SetAIType(GameCore::UnitAITypes{4});
}

} // namespace GameCore::AI::BehaviorTree
