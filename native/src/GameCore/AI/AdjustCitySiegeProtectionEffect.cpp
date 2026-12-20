#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2490
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySiegeProtectionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<CitySiegeData>();
    data->m_protect = amount;
    return data.release();
}

} // namespace GameCore::AI
