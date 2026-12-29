#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerResourceStockpileCapEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4130
GameEffectAnalysis::AnalysisData* AdjustPlayerResourceStockpileCapEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    StockpileData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4642, 0x33, 0) StockpileData;
        data->m_amount = amount;
        data->m_resource = ResourceTypes(processor.GetDefinitionIndex("ResourceType",
            Definitions::GetResourceDefinitions(), UINT32_MAX));
    }
    return data;
}

// Linux XP2 RVA 0x20d4260
bool AdjustPlayerResourceStockpileCapEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const StockpileData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (!analysis.City) return true;

    const auto& cityAi = analysis.City->GetCityBuildAI();
    FixedPoint bestValue(0);
    const ResourceTypes resourceType = data->m_resource;
    if (resourceType != static_cast<ResourceTypes>(-1)) {
        const auto* resource = Definitions::GetResourceDefinitions().At(static_cast<uint32>(data->m_resource));
        for (const Definition::Unit* const& unitDef : resource->GetStrategicUnitCollection()) {
            const auto value = cityAi.PresentValueOf(static_cast<UnitTypes>(unitDef->GetCollectionIndex()));
            bestValue = bestValue < value ? value : bestValue;
        }
    } else {
        for (Definition::Resource* const& resource : Definitions::GetResourceDefinitions()) {
            for (const Definition::Unit* const& unitDef : resource->GetStrategicUnitCollection()) {
                const auto value = cityAi.PresentValueOf(static_cast<UnitTypes>(unitDef->GetCollectionIndex()));
                bestValue = bestValue < value ? value : bestValue;
            }
        }
    }

    analysis.ExpectedBonusValue += bestValue.AsInt();
    return true;
}

} // namespace GameCore::AI
