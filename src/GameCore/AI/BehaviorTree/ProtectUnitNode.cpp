#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/IdList.hpp"
#include "au/GameCore/AI/BehaviorTree/ProtectUnitNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8cd0
ACTION_STATE ProtectUnitNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    ProtectUnitData & myData = data.ProtectUnit;
    GameCore::IdList myUnits;
    if (myData.UnitList.Get()) {
        auto it = myData.UnitList.Get()->begin();
        while (it != myData.UnitList.Get()->end()) {
            myUnits.push_back(it->Item);
            ++it;
        }
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    const FixedPoint healthPercent = myData.DamagePercentage.Get() ? *myData.DamagePercentage.Get() : FixedPoint(0.0f);
    myData.NumUnitsToProtect = 0;
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;

    const GameCore::AI::InfluenceMap & influenceMap = owner.GetInfluenceMap();
    for (unsigned int & unitId : myUnits) {
        const GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit->GetPlot() && unit->GetDamage() >= healthPercent.AsFloat() * unit->GetMaxDamage() &&
            influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0) {
            ++myData.NumUnitsToProtect;
        }
    }
    if (myData.NumUnitsToProtect > 0) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d8f30
void ProtectUnitNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    ProtectUnitData & myData = data.ProtectUnit;
    if (!player.IsHuman() && myData.NumUnitsToProtect > 0) {
        GameCore::IdList myUnits;
        if (myData.UnitList.Get()) {
            auto it = myData.UnitList.Get()->begin();
            while (it != myData.UnitList.Get()->end()) {
                myUnits.push_back(it->Item);
                ++it;
            }
        } else {
            player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        }

        FixedPoint healthPercent = myData.DamagePercentage.Get() ? *myData.DamagePercentage.Get() : FixedPoint(0.0f);
        const GameCore::AI::InfluenceMap & influenceMap = player.GetInfluenceMap();
        for (unsigned int & unitId : myUnits) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit->GetDamage() >= healthPercent.AsFloat() * unit->GetMaxDamage() &&
                unit->GetLocation().IsValid() && influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0) {
                const GameCore::Map::Plot::Instance * safePlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false, GameCore::PlotCoord(), 0);
                if (safePlot && safePlot->GetLocation() != unit->GetLocation()) {
                    unit->SetProcessedTurn(true);
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            safePlot->GetLocation().x, safePlot->GetLocation().y, 0),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (unit->IsFortifyable()) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::Fortify::MakeRequest(), GameCore::Unit::Operations::USE_REQUEST);
                    }
                    unit->FinishMoves();
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
