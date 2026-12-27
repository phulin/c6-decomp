#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustIgnoreZocEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cea20
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustIgnoreZocEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5112, 0x33, 0) IgnoreData;
    data->m_ignore = processor.GetBooleanValue("Ignore", true);
    return data;
}

// Linux XP2 RVA 0x20ceae0
bool AdjustIgnoreZocEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && !analysis.Unit->IgnoresZOC() && data->m_ignore) {
        const int cost = analysis.Player->GetUnits().GetCost(analysis.Unit->GetType());
        const float costAsFloat = static_cast<float>(cost);
        const float discount = Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(
                FixedPoint{discount * costAsFloat}, GameCore::YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI
