#include "Platform/Memory.hpp"
#include "GameCore/AI/CityDistrictProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/CityDistrictProductionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd1c0
GameEffectAnalysis::AnalysisData* CityDistrictProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const FixedPoint multiplier{float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f};
    if (multiplier != FixedPoint{0}) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            316, 0x33, 0) DistrictProductionData;
        data->m_multiplier = multiplier;
    }
    return data;
}

// Linux XP2 RVA 0x20bd310
bool CityDistrictProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;

    for (const auto& district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes districtType =
            DistrictTypes(district->GetCollectionIndex());
        if (!analysis.Player->GetDistricts().CanEverZone(districtType)) continue;
        if (analysis.City->GetDistricts().HasDistrict(districtType, true, false)) continue;

        const auto* location =
            analysis.City->GetCityBuildAI().GetBestLocationFor(districtType, false);
        if (!location) continue;

        analysis.ExpectedBonusValue +=
            analysis.City->GetCityBuildAI().PresentValueOf(districtType, location).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
