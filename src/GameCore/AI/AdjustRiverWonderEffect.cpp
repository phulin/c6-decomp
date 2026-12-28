#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustRiverWonderEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustRiverWonderEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbf20
GameEffectAnalysis::AnalysisData* AdjustRiverWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4399, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cc060
bool AdjustRiverWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AdjustCostData*>(baseData);

    if (analysis.City && analysis.Player) {
        const auto& cityAi = analysis.City->GetCityBuildAI();
        const auto& buildingDefs = Definitions::GetBuildingDefinitions();
        FixedPoint bestValue = 0;
        for (const auto& building : buildingDefs) {
            const auto buildingType = BuildingTypes(building->GetCollectionIndex());
            const auto* plot = cityAi.GetBestLocationFor(buildingType, nullptr, nullptr);
            if (building->IsRequiresPlacement() && plot && plot->IsRiver()) {
                const int curCost = building->GetCost();
                if (data->m_amount * curCost > bestValue) {
                    bestValue = data->m_amount * curCost;
                }
            }
        }

        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
