#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingYieldForDistrictEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
