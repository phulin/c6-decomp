#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitNoForeignSpreadEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da5d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitNoForeignSpreadEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("NoSpread", false)) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8371, 0x33, 0) ForeignSpreadData;
    data->m_noSpread = true;
    return data;
}

} // namespace GameCore::AI
