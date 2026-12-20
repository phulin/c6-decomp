#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Enable", false)) return nullptr;
    auto data = std::make_unique<TourismData>();
    data->m_enable = true;
    return data.release();
}

} // namespace GameCore::AI
