#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictCreationEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6df0
GameEffectAnalysis::AnalysisData* AdjustDistrictCreationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictCreationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3152, 0x33, 0) DistrictCreationData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_district = DistrictTypes(int(district));
    data->m_improvement = ImprovementTypes(processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_yieldFromAppeal = processor.GetBooleanValue("YieldBasedOnAppeal", true);
    data->m_replaceImprovement = processor.GetBooleanValue("MustReplaceImprovement", true);
    return data;
}

// Linux XP2 RVA 0x20c7020
bool AdjustDistrictCreationEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const DistrictCreationData*>(baseData);
    auto cityIt = analysis.Player->GetCities().Begin();
    while (cityIt != analysis.Player->GetCities().End()) {
        const auto* plot = cityIt->GetCityBuildAI().GetBestLocationFor(data->m_district, false);
        if (plot) {
            YieldTypes yield = YieldTypes(-1);
            const int val = analysis.Player->GetDistricts().GetDistrictCreationYield(
                yield, data->m_district, plot);
            if (val > 0) {
                const FixedPoint discounted = ValueManager::DiscountFixedAmount(
                    ValueManager::NormalizeYields(FixedPoint{val}, yield, analysis.Player),
                    FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
                analysis.ExpectedBonusValue += discounted.AsInt();
            }
        }
        ++cityIt;
    }
    return true;
}

} // namespace GameCore::AI
