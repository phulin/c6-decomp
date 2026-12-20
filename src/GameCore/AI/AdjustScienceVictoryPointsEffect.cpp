#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustScienceVictoryPointsEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6f70
GameEffectAnalysis::AnalysisData* AdjustScienceVictoryPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &ScienceVictoryData::m_amount);
}

// Linux XP2 RVA 0x20d7060
bool AdjustScienceVictoryPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& game = *analysis.Player->game;
    const auto own = analysis.Player->GetStats()->GetScienceVictoryPoints();
    int positive = 0, ahead = 0;
    for (int id : game.GetAliveMajors()) {
        const auto points = game.players[id].GetStats()->GetScienceVictoryPoints();
        positive += points > 0;
        ahead += points > own;
    }
    const auto race = PseudoYieldTypes(Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_SPACE_RACE"));
    const auto value = ValueManager::NormalizePseudoYields(FixedPoint{positive + ahead * ahead}, race,
                                                           analysis.Player, PlayerTypes{-1});
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e02a0
AdjustScienceVictoryPointsEffect::ScienceVictoryData::ScienceVictoryData() = default;

// Linux XP2 RVA 0x20e22c0
AdjustScienceVictoryPointsEffect::ScienceVictoryData::~ScienceVictoryData() = default;

} // namespace GameCore::AI
