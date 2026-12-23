#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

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

} // namespace GameCore::AI
