#include "Platform/Memory.hpp"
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
    FreeResourceVisbilityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6919, 0x33, 0) FreeResourceVisbilityData;
    data->m_resource = ResourceTypes(resource);
    return data;
}

} // namespace GameCore::AI
