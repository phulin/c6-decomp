#include "GameCore/AI/AdjustCityTourismEffect.hpp"

#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c28a0
GameEffectAnalysis::AnalysisData* AdjustCityTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("ScalingFactor", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CityTourismData>();
    data->m_multiplier = float(amount) * 0.01f;
    data->m_improvement = static_cast<ImprovementTypes>(
        processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_greatWorkType = static_cast<GreatWorkObjectTypes>(
        processor.GetDefinitionIndex("GreatWorkObjectType", Definitions::GetGreatWorkObjectTypeDefinitions(), UINT32_MAX));
    data->m_effectsWonders = processor.GetBooleanValue("BoostsWonders", false);
    return data.release();
}

// Linux XP2 RVA 0x20c2a80
bool AdjustCityTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    FixedPoint amount{0};
    if (data->m_greatWorkType != GreatWorkObjectTypes{-1}) {
        const auto& rates = analysis.City->yields;
        const auto* source = rates ? rates->great_work_source : nullptr;
        if (!source || !source->buildings || !source->rules.great_works) return false;
        const int count = source->buildings->GetNumGreatWorks(*source->rules.great_works, int(data->m_greatWorkType));
        if (count > 0) amount += data->m_multiplier * FixedPoint{source->GetTourismFromGreatWorks(false) / count};
    }
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddf20
AdjustCityTourismEffect::CityTourismData::CityTourismData() = default;

// Linux XP2 RVA 0x20e11b0
AdjustCityTourismEffect::CityTourismData::~CityTourismData() = default;

} // namespace GameCore::AI
