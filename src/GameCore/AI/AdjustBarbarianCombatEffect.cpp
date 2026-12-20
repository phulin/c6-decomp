#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustBarbarianCombatEffect.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Simulation/YieldAnalysis.hpp"

#include <cmath>

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3150
GameEffectAnalysis::AnalysisData* AdjustBarbarianCombatEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CombatAdjustmentData>();
    data->m_multiplier = std::exp(Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * float(amount));
    return data.release();
}

// Linux XP2 RVA 0x20d32a0
bool AdjustBarbarianCombatEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CombatAdjustmentData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    const auto& player = *analysis.Player;
    const auto* map = player.game ? player.game->map_instance : nullptr;
    const auto* plot = map ? analysis.Unit->GetPlot(map->grid) : nullptr;
    if (!plot || !Simulation::Fortify::IsCombat(player.GetUnits()->movement.units.at(analysis.Unit->GetID())))
        return true;

    if (!player.external_targets) throw std::logic_error("military policy analysis needs the active targets");
    const auto& knowledge = player.GetTargets().GetKnowledgeBase();
    const auto* area = map->GetAreas().Get(map->build.tiles.at(plot->index).area);
    FixedPoint barbarians{0};
    for (int id : player.game->GetAliveBarbarianIDs())
        barbarians += FixedPoint{knowledge.GetArmyStrength(PlayerTypes(id), area, nullptr, 10)};
    const FixedPoint own{knowledge.GetArmyStrength(PlayerTypes(player.GetID()), area, nullptr, 10)};
    if (own < barbarians) {
        const auto value = ValueManager::DiscountTimedIncomeStream(data->m_multiplier, FixedPoint{analysis.DiscountRate},
                                                                   analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20dfd20
AdjustBarbarianCombatEffect::CombatAdjustmentData::CombatAdjustmentData() = default;

// Linux XP2 RVA 0x20e1f60
AdjustBarbarianCombatEffect::CombatAdjustmentData::~CombatAdjustmentData() = default;

} // namespace GameCore::AI
