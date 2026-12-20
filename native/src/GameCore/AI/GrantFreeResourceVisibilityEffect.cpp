#include "GameCore/AI/GrantFreeResourceVisibilityEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d53d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFreeResourceVisibilityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (resource == UINT32_MAX) return nullptr;
    auto data = std::make_unique<FreeResourceVisbilityData>();
    data->m_resource = ResourceTypes(resource);
    return data.release();
}

} // namespace GameCore::AI
