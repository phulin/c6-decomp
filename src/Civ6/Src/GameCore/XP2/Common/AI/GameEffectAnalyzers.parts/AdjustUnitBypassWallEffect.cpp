#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "au/GameCore/AI/AdjustUnitBypassWallEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd2d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitBypassWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4737, 0x33, 0) BypassData;
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data;
}

// Linux XP2 RVA 0x20cd390
bool AdjustUnitBypassWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
