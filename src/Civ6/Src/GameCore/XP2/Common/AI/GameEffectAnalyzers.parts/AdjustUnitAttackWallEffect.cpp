#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "au/GameCore/AI/AdjustUnitAttackWallEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4878, 0x33, 0) AttackData;
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data;
}

// Linux XP2 RVA 0x20cdb60
bool AdjustUnitAttackWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
