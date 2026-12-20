#include "GameCore/AI/AdjustEraScoreCivicBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3d30
GameEffectAnalysis::AnalysisData* AdjustEraScoreCivicBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &EraScoreData::m_amount);
}

// Linux XP2 RVA 0x20d3e20
bool AdjustEraScoreCivicBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || analysis.DiscountRate != 0.0f) return true;
    const int count = Simulation::ResearchAnalysis::CountAvailable<Game::Culture>(
        *analysis.Player, *analysis.Player->GetCulture(), Definitions::GetCivicDefinitions());
    Simulation::YieldAnalysis::Accumulate(analysis, count);
    return true;
}

// Linux XP2 RVA 0x20dfdc0
AdjustEraScoreCivicBoostEffect::EraScoreData::EraScoreData() = default;

// Linux XP2 RVA 0x20e1fe0
AdjustEraScoreCivicBoostEffect::EraScoreData::~EraScoreData() = default;

} // namespace GameCore::AI
