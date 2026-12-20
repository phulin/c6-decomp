#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/AI/AdjustAllianceTourismEffect.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc3a0
GameEffectAnalysis::AnalysisData* AdjustAllianceTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsFloat();
    if (amount == 0.0f) return nullptr;
    auto data = std::make_unique<AllianceTourismData>();
    data->m_Amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20dc4d0
bool AdjustAllianceTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* game = analysis.Player->game;
    const auto* state = game ? game->player_lifecycle.diplomacy : nullptr;
    const auto* tourism = state ? state->tourism.at(int(analysis.Opponent)) : nullptr;
    if (!tourism) return false;
    const auto amount = FixedPoint::FromRaw(tourism->GetTourism()) * data->m_Amount;
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0ba0
AdjustAllianceTourismEffect::AllianceTourismData::AllianceTourismData() = default;

// Linux XP2 RVA 0x20e2b70
AdjustAllianceTourismEffect::AllianceTourismData::~AllianceTourismData() = default;

} // namespace GameCore::AI
