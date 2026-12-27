#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "au/GameCore/AI/AdjustMoveAndAttackEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf0e0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustMoveAndAttackEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5214, 0x33, 0) AttackData;
    data->m_enable = processor.GetBooleanValue("CanAttack", true);
    return data;
}

// Linux XP2 RVA 0x20cf1a0
bool AdjustMoveAndAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const AttackData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && !analysis.Unit->GetCanAttackAfterMoving() && data->m_enable) {
        const float bonus = static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) *
            Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI
