#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantAllTechBoostByEra.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2da0
GameEffectAnalysis::AnalysisData* GrantAllTechBoostByEra::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto& eras = Definitions::GetEraDefinitions();
    const auto start = processor.GetDefinitionIndex("StartEraType", eras, UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", eras, UINT32_MAX);
    if (start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    auto data = std::make_unique<EraData>();
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data.release();
}

// Linux XP2 RVA 0x20d2ec0
bool GrantAllTechBoostByEra::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const EraData*>(baseData);
    auto total = Simulation::ResearchAnalysis::SumBoosts<Game::Techs>(
        *analysis.Player, *analysis.Player->GetTechs(), data.m_startEra, data.m_endEra,
        &Definition::Era::GetTechCollectionReference);
    const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE"));
    const auto income = ValueManager::NormalizeYields(total.value, yield, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dfc90
GrantAllTechBoostByEra::EraData::EraData() = default;

// Linux XP2 RVA 0x20e1f40
GrantAllTechBoostByEra::EraData::~EraData() = default;

} // namespace GameCore::AI
