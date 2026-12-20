#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7670
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<FavorPerTurnData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20c7760
bool AdjustDiplomaticFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FavorPerTurnData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto favor = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
    const auto income = ValueManager::NormalizePseudoYields(
        FixedPoint{data->m_amount}, favor, analysis.Player, PlayerTypes{-1});
    Simulation::YieldAnalysis::AddIncome(analysis, income);
    return true;
}

// Linux XP2 RVA 0x20de910
AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData::FavorPerTurnData() = default;

// Linux XP2 RVA 0x20e15b0
AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData::~FavorPerTurnData() = default;

} // namespace GameCore::AI
