#include "GameCore/AI/AdjustCivicBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4b20
GameEffectAnalysis::AnalysisData* AdjustCivicBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &ExtraBoostData::m_amount);
}

// Linux XP2 RVA 0x20c4c10
bool AdjustCivicBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || analysis.DiscountRate != 0.0f) return true;
    const int count = Simulation::ResearchAnalysis::CountAvailable<Game::Culture>(
        *analysis.Player, *analysis.Player->GetCulture(), Definitions::GetCivicDefinitions());
    Simulation::YieldAnalysis::Accumulate(analysis, count);
    return true;
}

// Linux XP2 RVA 0x20de3d0
AdjustCivicBoostEffect::ExtraBoostData::ExtraBoostData() = default;

// Linux XP2 RVA 0x20e1330
AdjustCivicBoostEffect::ExtraBoostData::~ExtraBoostData() = default;

} // namespace GameCore::AI
