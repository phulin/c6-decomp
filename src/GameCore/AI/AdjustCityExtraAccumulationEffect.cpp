#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityExtraAccumulationEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityExtraAccumulationEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0830
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityExtraAccumulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAccumulationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1254, 0x33, 0) CityAccumulationData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0920
bool AdjustCityExtraAccumulationEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * const data = static_cast<const CityAccumulationData *>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;

    const City::Resources & cityResources = analysis.City->GetResources();
    for (auto * const & resource : Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceClassTypeHash() != 0xc163880au) continue;

        if (cityResources.CountLocalResourceTypes(
                static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) <= 0) continue;

        const int iBonus = cityResources.CountLocalResourceTypes(
            static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, static_cast<ResourceTypes>(resource->GetCollectionIndex()), iBonus,
            FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
