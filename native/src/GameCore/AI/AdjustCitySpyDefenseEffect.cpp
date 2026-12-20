#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySpyDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<CitySpyData>();
    data->m_amount = FixedPoint{0.01f};
    return data.release();
}

} // namespace GameCore::AI
