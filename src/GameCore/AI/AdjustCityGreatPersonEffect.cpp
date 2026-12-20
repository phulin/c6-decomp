#include "GameCore/AI/AdjustCityGreatPersonEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0de0
GameEffectAnalysis::AnalysisData* AdjustCityGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<GreatPersonData>();
    // XP2 applies the percentage conversion twice before Q8 assignment.
    data->m_percentIncrease = float(amount) * 0.01f * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20c0f30
bool AdjustCityGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;
    const auto increase = static_cast<const GreatPersonData*>(baseData)->m_percentIncrease;
    for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto* ref = row->GetPseudoYieldReference();
        if (!ref || ref->GetCollectionIndex() == UINT32_MAX) continue;
        if (!analysis.City->HasCityBuildAI()) return false;
        const auto yield = PseudoYieldTypes(int(ref->GetCollectionIndex()));
        const auto amount = analysis.City->GetCityBuildAI().GetCityPseudoYield(yield) * increase;
        const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
        // Each valid class replaces the score, including any earlier bonus.
        analysis.ExpectedBonusValue = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20ddca0
AdjustCityGreatPersonEffect::GreatPersonData::GreatPersonData() = default;

// Linux XP2 RVA 0x20e0f70
AdjustCityGreatPersonEffect::GreatPersonData::~GreatPersonData() = default;

} // namespace GameCore::AI
