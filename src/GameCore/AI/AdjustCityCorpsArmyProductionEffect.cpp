#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/AdjustCityCorpsArmyProductionEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0130
GameEffectAnalysis::AnalysisData* AdjustCityCorpsArmyProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CorpsDiscountData>();
    data->m_amount = float(amount) * 0.01f;
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    data->m_domain = DomainTypes(Simulation::NameToDomainType(Utilities::MakeHash(domain.c_str())));
    return data.release();
}

// Linux XP2 RVA 0x20c02d0
bool AdjustCityCorpsArmyProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CorpsDiscountData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || !analysis.City) return false;
    if (!analysis.City->m_pCityBuildAI) return false;
    const auto& build = analysis.City->GetCityBuildAI();
    const int domain = int(data->m_domain);
    const auto value = data->m_amount * FixedPoint::FromRaw(build.UnitValue(build.GetBestUnitToBuild(domain)));
    const auto* units = analysis.Player->GetUnits();
    if (!units || !units->unit_manager) return false;
    const auto& training = units->unit_manager->training;
    const bool corps = training.CanFormMilitaryFormation(domain, 1, nullptr);
    if (corps) Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    if (training.CanFormMilitaryFormation(domain, 2, nullptr))
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    else if (!corps)
        Simulation::YieldAnalysis::Accumulate(analysis, (value * FixedPoint{0.5f}).AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddbc0
AdjustCityCorpsArmyProductionEffect::CorpsDiscountData::CorpsDiscountData() = default;

// Linux XP2 RVA 0x20e0eb0
AdjustCityCorpsArmyProductionEffect::CorpsDiscountData::~CorpsDiscountData() = default;

} // namespace GameCore::AI
