#include "GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee0b0
GameRequirementAnalysis::DataPtr PlotAdjacentToOwnerRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee0c0
bool PlotAdjacentToOwnerRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player) return false;
    if (!analysis.Unit) return true;
    if (analysis.Unit1 != UnitTypes{-1}) {
        for (const auto& [id, unit] : analysis.Player->GetUnits()->GetList()) {
            if (unit.GetType() == int(analysis.Unit1) && unit.GetAiController() == UINT32_MAX) return false;
        }
    }
    const auto id = analysis.Unit->GetAiController();
    if (id != UINT32_MAX && analysis.Player->behavior_trees) {
        const auto* tree = analysis.Player->GetBehaviorTreeManager().FindById(id);
        if (tree && tree->GetOperation()) return true;
    }
    return analysis.Player != nullptr;
}

} // namespace GameCore::AI
