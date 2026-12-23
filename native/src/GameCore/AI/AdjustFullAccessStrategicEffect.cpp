#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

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

} // namespace GameCore::AI
