#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityIgnoreStrategicsEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    IgnoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1441, 0x33, 0) IgnoreData;
    data->m_shouldIgnore = amount;
    return data;
}

// Linux XP2 RVA 0x20c13d0
bool AdjustCityIgnoreStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    for (const auto& resource : Definitions::GetResourceDefinitions()) {
        if (!Definition::Utility::IsResourceStrategic(
                static_cast<ResourceTypes>(resource->GetCollectionIndex())))
            continue;

        if (ValueManager::GainResourceValue(
                *analysis.Player,
                static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                1, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon) >
            FixedPoint{0}) {
            const auto currentProduction =
                analysis.City->GetCityBuildAI().GetCityYield(GameCore::YIELD_PRODUCTION);
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    currentProduction, GameCore::YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI
