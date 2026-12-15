#include "GameCore/AI/AdjustUnitSightEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/UnitModifierValue.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0250
GameEffectAnalysis::AnalysisData* AdjustUnitSightEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new SightData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d0340
bool AdjustUnitSightEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || !analysis.Unit) return true;
    const auto cost = Simulation::UnitModifierValue::Cost(analysis);
    const int delta = static_cast<const SightData*>(baseData)->m_amount;
    const float amount = float(delta) * (float(cost) * 0.25f) / float(analysis.Unit->GetSightRange());
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto value = ValueManager::NormalizeYields(FixedPoint{amount}, production, analysis.Player);
    const auto bonus = ValueManager::DiscountFixedAmount(value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20df3e0
AdjustUnitSightEffect::SightData::SightData() = default;

// Linux XP2 RVA 0x20e1be0
AdjustUnitSightEffect::SightData::~SightData() = default;

} // namespace GameCore::AI
