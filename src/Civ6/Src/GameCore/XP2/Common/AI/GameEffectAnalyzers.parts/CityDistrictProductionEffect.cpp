#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
