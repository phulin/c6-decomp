#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBuildingYieldForDistrictEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bed20
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldForDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (district != UINT32_MAX && yield != UINT32_MAX) {
        const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            780, 0x33, 0) DistrictYieldData;
        data->m_amount = amount;
        data->m_district = DistrictTypes(int(district));
        data->m_yield = YieldTypes(int(yield));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20beef0
bool AdjustBuildingYieldForDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* data = static_cast<const DistrictYieldData*>(baseData);

    if (analysis.City) {
        const auto* district = analysis.DistrictInstance;
        if (!district) {
            district = analysis.City->GetDistricts().GetDistrict(data->m_district, true);
        }

        if (district) {
            const auto* districtDef =
                Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(district->GetType()));
            if (districtDef->GetReplacesCollection().GetCount()) {
                districtDef = districtDef->GetReplacesCollection().At(0)->GetBaseDistrictReference();
            }
            for (const auto* const districtBuilding : districtDef->GetBuildingCollectionReference()) {
                if (analysis.Player && !analysis.Player->GetCities().CanEverConstruct(
                        static_cast<BuildingTypes>(districtBuilding->GetCollectionIndex()))) {
                    continue;
                }

                int currentYield = 0;
                for (const auto& bldgYield : districtBuilding->GetYieldChanges()) {
                    if (bldgYield->GetYieldReference()->GetCollectionIndex() ==
                        static_cast<uint32_t>(data->m_yield)) {
                        currentYield += bldgYield->GetYieldChange();
                    }
                }

                FixedPoint bonus = ValueManager::DiscountTimedIncomeStream(
                    ValueManager::NormalizeYields(data->m_amount * currentYield, data->m_yield, analysis.Player),
                    analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon);
                if (!analysis.City->GetBuildings().HasBuilding(
                        static_cast<BuildingTypes>(districtBuilding->GetCollectionIndex()))) {
                    bonus *= 0.5f;
                }
                analysis.ExpectedBonusValue += bonus.AsInt();
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
