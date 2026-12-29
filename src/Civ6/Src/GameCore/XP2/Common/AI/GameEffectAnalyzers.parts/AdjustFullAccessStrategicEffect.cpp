#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
