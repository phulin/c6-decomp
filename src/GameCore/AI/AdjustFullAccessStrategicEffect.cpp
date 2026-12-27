#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustFullAccessStrategicEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8cc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustFullAccessStrategicEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FullAccessData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool access = processor.GetBooleanValue("Access", true);
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7925, 0x33, 0) FullAccessData;
    data->m_Access = access;
    return data;
}

// Linux XP2 RVA 0x20d8d80
bool AdjustFullAccessStrategicEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const FullAccessData*>(baseData);
    if (!data) return false;

    if (analysis.Player) {
        for (const auto& resource : Definitions::GetResourceDefinitions()) {
            if (resource->GetResourceClassTypeHash() !=
                Utilities::MakeHash("RESOURCECLASS_STRATEGIC"))
                continue;

            const int eachValue = ValueManager::GainResourceValue(
                *analysis.Player,
                static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                data->m_Access * 2 - 1, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn, analysis.TimeHorizon).AsInt();
            analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                FixedPoint{eachValue}, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI
