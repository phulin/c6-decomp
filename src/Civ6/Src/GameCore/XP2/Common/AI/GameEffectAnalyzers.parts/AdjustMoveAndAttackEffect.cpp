#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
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
