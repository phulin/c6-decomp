#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/ExploreMapEffect.hpp"

#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1b90
GameEffectAnalysis::AnalysisData* ExploreMapEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d1ba0
bool ExploreMapEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Player) return true;
    const auto& player = *analysis.Player;
    if (!player.external_targets) return false;
    const auto add = [&](FixedPoint amount) {
        const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    };
    add(FixedPoint{player.GetTargets().NumUnrevealedTiles()});
    add(FixedPoint{float(player.GetTargets().NumNotVisibleTiles()) * 0.5f});
    return true;
}

} // namespace GameCore::AI
