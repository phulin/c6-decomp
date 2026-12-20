#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantRandomCivicBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5e20
GameEffectAnalysis::AnalysisData* GrantRandomCivicBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto start = processor.GetDefinitionIndex("StartEraType", eras, UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", eras, UINT32_MAX);
    if (!amount || start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    auto data = std::make_unique<BoostData>();
    data->m_amount = amount;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data.release();
}

// Linux XP2 RVA 0x20d5fa0
bool GrantRandomCivicBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const BoostData*>(baseData);
    auto total = Simulation::ResearchAnalysis::SumBoosts<Game::Culture>(
        *analysis.Player, *analysis.Player->GetCulture(), data.m_startEra, data.m_endEra,
        &Definition::Era::GetCivicCollectionReference);
    if (total.count <= 0) return true;
    total.value /= FixedPoint{total.count};
    const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE"));
    const auto income = ValueManager::NormalizeYields(total.value, yield, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0110
GrantRandomCivicBoostEffect::BoostData::BoostData() = default;

// Linux XP2 RVA 0x20e21e0
GrantRandomCivicBoostEffect::BoostData::~BoostData() = default;

} // namespace GameCore::AI
