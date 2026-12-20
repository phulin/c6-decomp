#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantRandomTechBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d59c0
GameEffectAnalysis::AnalysisData* GrantRandomTechBoostEffect::InitializeData(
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

// Linux XP2 RVA 0x20d5b40
bool GrantRandomTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const BoostData*>(baseData);
    auto total = Simulation::ResearchAnalysis::SumBoosts<Game::Techs>(
        *analysis.Player, *analysis.Player->GetTechs(), data.m_startEra, data.m_endEra,
        &Definition::Era::GetTechCollectionReference);
    if (total.count <= 0) return true;
    total.value /= FixedPoint{total.count};
    const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE"));
    const auto income = ValueManager::NormalizeYields(total.value, yield, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e00f0
GrantRandomTechBoostEffect::BoostData::BoostData() = default;

// Linux XP2 RVA 0x20e21c0
GrantRandomTechBoostEffect::BoostData::~BoostData() = default;

} // namespace GameCore::AI
