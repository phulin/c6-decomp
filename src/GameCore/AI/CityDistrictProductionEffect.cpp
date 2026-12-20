#include "GameCore/AI/CityDistrictProductionEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd1c0
GameEffectAnalysis::AnalysisData* CityDistrictProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const FixedPoint multiplier{float(amount) * 0.01f};
    if (multiplier == FixedPoint{0}) return nullptr;
    auto data = std::make_unique<DistrictProductionData>();
    data->m_multiplier = multiplier;
    return data.release();
}

// Linux XP2 RVA 0x20bd310
bool CityDistrictProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;
    const auto* districts = analysis.Player->GetDistricts();
    const auto* local = analysis.City->GetDistricts().production;
    if (!districts || !local || !analysis.City->m_pCityBuildAI) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        const int type = int(row->GetCollectionIndex());
        if (!districts->CanEverZone(type) || local->GetNumDistrictsOfType(type, true, false)) continue;
        const auto* site = build.GetBestLocationFor(DistrictTypes(type), false);
        if (site) Simulation::YieldAnalysis::Accumulate(
            analysis, FixedPoint::FromRaw(build.DistrictValue(type, site)).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20dd2e0
CityDistrictProductionEffect::DistrictProductionData::DistrictProductionData() = default;

// Linux XP2 RVA 0x20e0c20
CityDistrictProductionEffect::DistrictProductionData::~DistrictProductionData() = default;

} // namespace GameCore::AI
