#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8cc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustFullAccessStrategicEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool access = processor.GetBooleanValue("Access", true);
    auto data = std::make_unique<FullAccessData>();
    data->m_Access = access;
    return data.release();
}

} // namespace GameCore::AI
