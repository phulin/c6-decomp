#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantYieldFromYieldRateEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6800
GameEffectAnalysis::AnalysisData* GrantYieldFromYieldRateEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Multiplier", 0)).AsInt();
    const auto& yields = Definitions::GetYieldDefinitions();
    const auto granted = processor.GetDefinitionIndex("YieldToGrant", yields, UINT32_MAX);
    const auto based = processor.GetDefinitionIndex("YieldToBaseOn", yields, UINT32_MAX);
    if (!amount || granted == UINT32_MAX || based == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GrantYieldData>();
    data->m_multiplier = amount;
    data->m_yieldGranted = YieldTypes(granted);
    data->m_yieldBased = YieldTypes(based);
    return data.release();
}

// Linux XP2 RVA 0x20d6980
bool GrantYieldFromYieldRateEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    auto* game = analysis.Player->game;
    if (!game) return false;
    const auto* builder = game->map_instance ? &game->map_instance->build : game->GetSignals().build;
    if (!builder) return false;
    const auto& defs = builder->yields.defs;
    const auto rate = FixedPoint::FromRaw(analysis.Player->GetYieldRate(unsigned(data->m_yieldBased), defs));
    const auto amount = ValueManager::NormalizeYields(rate * FixedPoint{data->m_multiplier},
        data->m_yieldGranted, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e01c0
GrantYieldFromYieldRateEffect::GrantYieldData::GrantYieldData() = default;

// Linux XP2 RVA 0x20e2260
GrantYieldFromYieldRateEffect::GrantYieldData::~GrantYieldData() = default;

} // namespace GameCore::AI
