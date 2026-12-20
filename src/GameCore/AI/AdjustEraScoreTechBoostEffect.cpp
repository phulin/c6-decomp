#include "GameCore/AI/AdjustEraScoreTechBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3f30
GameEffectAnalysis::AnalysisData* AdjustEraScoreTechBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &EraScoreData::m_amount);
}

// Linux XP2 RVA 0x20d4020
bool AdjustEraScoreTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || analysis.DiscountRate != 0.0f) return true;
    const int count = Simulation::ResearchAnalysis::CountAvailable<Game::Techs>(
        *analysis.Player, *analysis.Player->GetTechs(), Definitions::GetTechnologyDefinitions());
    Simulation::YieldAnalysis::Accumulate(analysis, count);
    return true;
}

// Linux XP2 RVA 0x20dfde0
AdjustEraScoreTechBoostEffect::EraScoreData::EraScoreData() = default;

// Linux XP2 RVA 0x20e2000
AdjustEraScoreTechBoostEffect::EraScoreData::~EraScoreData() = default;

} // namespace GameCore::AI
