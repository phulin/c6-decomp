#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsPercentEffect.hpp"

#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6460
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPtsPercentEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &GreatPersonData::m_amount);
}

// Linux XP2 RVA 0x20c6550
bool AdjustGreatPersonPtsPercentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (analysis.Player->GetID() != int(analysis.Opponent)) return true;
    const auto* points = analysis.Player->GetGreatPeoplePoints();
    if (!points) return false;
    const auto earned = FixedPoint::FromRaw(points->GetPointsEarnedThisTurn(int(analysis.GreatPersonClass)));
    const auto percent = static_cast<const GreatPersonData*>(baseData)->m_amount;
    const auto amount = earned * FixedPoint{0.01f} * FixedPoint{percent};
    const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    const auto income = ValueManager::NormalizeYields(amount, gold, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de740
AdjustGreatPersonPtsPercentEffect::GreatPersonData::GreatPersonData() = default;

// Linux XP2 RVA 0x20e14d0
AdjustGreatPersonPtsPercentEffect::GreatPersonData::~GreatPersonData() = default;

} // namespace GameCore::AI
