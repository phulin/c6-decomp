#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantFreeResourceExtractionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d51c0
GameEffectAnalysis::AnalysisData* GrantFreeResourceExtractionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    FreeResourceExtractionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount || resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7713, 0x33, 0) FreeResourceExtractionData;
    data->m_amount = amount;
    data->m_resource = ResourceTypes(resource);
    return data;
}

// Linux XP2 RVA 0x20d52f0
bool GrantFreeResourceExtractionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;
    const auto* const data = static_cast<const FreeResourceExtractionData*>(baseData);
    const City::Resources& cityResources = analysis.City->GetResources();
    if (cityResources.CountLocalResourceTypes(data->m_resource, true) > 0) {
        const int iBonus = cityResources.CountLocalResourceTypes(data->m_resource, true) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, data->m_resource, iBonus, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
