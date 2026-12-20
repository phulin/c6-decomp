#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c74b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<PlayerFavorData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20c75a0
bool AdjustDiplomaticFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerFavorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de8f0
AdjustDiplomaticFavorEffect::PlayerFavorData::PlayerFavorData() = default;

// Linux XP2 RVA 0x20e1590
AdjustDiplomaticFavorEffect::PlayerFavorData::~PlayerFavorData() = default;

} // namespace GameCore::AI
