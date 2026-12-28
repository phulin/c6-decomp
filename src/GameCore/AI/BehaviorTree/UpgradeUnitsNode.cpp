#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "au/GameCore/AI/BehaviorTree/UpgradeUnitsNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d98a0
ACTION_STATE UpgradeUnitsNode::Update(
    NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    GameCore::IdList unitIds;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), unitIds);
    if (unitIds.size() > 0) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d9930
void UpgradeUnitsNode::Execute(
    NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const UpgradeUnitsData & myData = data.UpgradeUnits;
    const bool canDelete = !myData.CanDelete.Get() || *myData.CanDelete.Get();
    if (player.IsHuman()) return;

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit) continue;

        if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(unit, false, nullptr)) {
            if (player.GetEconomicAI().TryUpgradeUnit(unit) || !canDelete) continue;

            if (GameCore::Unit::Upgrade::Manager::Get().ResourceForUpgrade(unit) !=
                    static_cast<GameCore::ResourceTypes>(-1)) {
                if (unit->GetExperience().GetLevel() > 1) continue;
                if (player.GetUnits().GetNumUnitsOfType(unit->GetType()) < 11) continue;
            }

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        } else if (!GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(unit, true, nullptr)) {
            unit->SetAiController(0xffffffffu);
            unit->SetProcessedTurn(true);
            if (!canDelete) continue;

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        } else {
            if (!canDelete) continue;
            if (!unit->GetPlot()) continue;
            if (unit->GetPlot()->GetOwner() != unit->GetOwner()) continue;
            if (GameCore::Unit::Upgrade::Manager::Get().ResourceForUpgrade(unit) !=
                    static_cast<GameCore::ResourceTypes>(-1)) continue;

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
