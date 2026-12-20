#include "GameCore/AI/AdjustTechBoostEffect.hpp"
#include "Simulation/ResearchAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4d20
GameEffectAnalysis::AnalysisData* AdjustTechBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &ExtraBoostData::m_amount);
}

// Linux XP2 RVA 0x20c4e10
bool AdjustTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || analysis.DiscountRate != 0.0f) return true;
    const int count = Simulation::ResearchAnalysis::CountAvailable<Game::Techs>(
        *analysis.Player, *analysis.Player->GetTechs(), Definitions::GetTechnologyDefinitions());
    Simulation::YieldAnalysis::Accumulate(analysis, count);
    return true;
}

// Linux XP2 RVA 0x20de410
AdjustTechBoostEffect::ExtraBoostData::ExtraBoostData() = default;

// Linux XP2 RVA 0x20e1350
AdjustTechBoostEffect::ExtraBoostData::~ExtraBoostData() = default;

} // namespace GameCore::AI
