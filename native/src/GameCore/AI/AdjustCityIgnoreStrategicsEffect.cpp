#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<IgnoreData>();
    data->m_shouldIgnore = amount;
    return data.release();
}

} // namespace GameCore::AI
