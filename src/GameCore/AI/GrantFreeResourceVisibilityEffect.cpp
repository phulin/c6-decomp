#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/GrantFreeResourceVisibilityEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d53d0
GameEffectAnalysis::AnalysisData* GrantFreeResourceVisibilityEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (resource == UINT32_MAX) return nullptr;
    auto data = std::make_unique<FreeResourceVisbilityData>();
    data->m_resource = ResourceTypes(resource);
    return data.release();
}

// Linux XP2 RVA 0x20d54a0
bool GrantFreeResourceVisibilityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FreeResourceVisbilityData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return false;
    auto* game = analysis.Player->game;
    if (!game) return false;
    const auto* builder = game->map_instance ? &game->map_instance->build : game->GetSignals().build;
    if (!builder) return false;
    const auto& rules = builder->yields;
    if (!Map::Resource::Manager::IsResourceVisible(rules, analysis.Player->GetID(), int(data->m_resource)))
        Simulation::YieldAnalysis::Accumulate(analysis, 150);
    return true;
}

// Linux XP2 RVA 0x20e0070
GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData::FreeResourceVisbilityData() = default;

// Linux XP2 RVA 0x20e2140
GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData::~FreeResourceVisbilityData() = default;

} // namespace GameCore::AI
