#include "GameEffects/Requirements/PlotAdjacentResourceClassTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentResourceClassTypeMatches.cpp.h"

#include <cstring>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b990
void PlotAdjacentResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238bb40
// Linux XP2 RVA 0x238bbb0
PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    m_ResourceChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238b980
const char* PlotAdjacentResourceClassTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238b9a0
bool PlotAdjacentResourceClassTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_ResourceClassType = arguments.GetStringValue("ResourceClassType", "");

    auto& signals = parameters.GameEffects.GetSignals();
    const auto onResourceHarvested = [this](const GameCore::Map::Plot::Instance*, GameCore::ResourceTypes resource) {
        OnResourceHarvested(resource);
    };
    m_ResourceChangedEventHandle = signals.OnResourceHarvested.Subscribe(onResourceHarvested);
    return true;
}

// Linux XP2 RVA 0x238bbd0
GameEffects::RequirementState PlotAdjacentResourceClassTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    const auto resourceType = plot->GetResourceType();
    if (resourceType == GameCore::ResourceTypes::NO_RESOURCE) return GameEffects::RequirementState::NotMet;

    const auto* resource = GameCore::Definitions::GetResourceDefinitions().At(
        static_cast<uint32_t>(resourceType));
    return std::strcmp(resource->GetResourceClassType(), m_ResourceClassType.c_str()) == 0
        ? GameEffects::RequirementState::Met
        : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238bc40
void PlotAdjacentResourceClassTypeMatches::OnResourceHarvested(GameCore::ResourceTypes) {
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentResourceClassTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>> autoregPlotAdjacentResourceClassTypeMatches;
}
