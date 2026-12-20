#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/UnitModifierValue.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cea20
GameEffectAnalysis::AnalysisData* AdjustIgnoreZocEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<IgnoreData>();
    data->m_ignore = processor.GetBooleanValue("Ignore", true);
    return data.release();
}

// Linux XP2 RVA 0x20ceae0
bool AdjustIgnoreZocEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    const auto& moving = analysis.Player->GetUnits()->movement.units.at(analysis.Unit->GetID());
    if (moving.IgnoresZOC() || !data->m_ignore) return true;
    const float cost = float(Simulation::UnitModifierValue::Cost(analysis));
    const auto amount = FixedPoint{Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT() * cost};
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto income = ValueManager::NormalizeYields(amount, production, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df170
AdjustIgnoreZocEffect::IgnoreData::IgnoreData() = default;

// Linux XP2 RVA 0x20e1aa0
AdjustIgnoreZocEffect::IgnoreData::~IgnoreData() = default;

} // namespace GameCore::AI
