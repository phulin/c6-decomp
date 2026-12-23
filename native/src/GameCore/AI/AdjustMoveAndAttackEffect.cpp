#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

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

} // namespace GameCore::AI
