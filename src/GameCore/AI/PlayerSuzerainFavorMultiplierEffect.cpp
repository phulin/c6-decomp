#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/PlayerSuzerainFavorMultiplierEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cac20
GameEffectAnalysis::AnalysisData* PlayerSuzerainFavorMultiplierEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &SuzerainFavorMultiplierFavorData::m_amount);
}

// Linux XP2 RVA 0x20cad10
bool PlayerSuzerainFavorMultiplierEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const SuzerainFavorMultiplierFavorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const int count = Simulation::InfluenceAnalysis::Tributaries(*analysis.Player);
    const int favor = int(unsigned(count) * unsigned(data->m_amount));
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{favor}, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    return value.AsInt() != 0;
}

// Linux XP2 RVA 0x20dec10
PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData::SuzerainFavorMultiplierFavorData() = default;

// Linux XP2 RVA 0x20e17d0
PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData::~SuzerainFavorMultiplierFavorData() = default;

} // namespace GameCore::AI
