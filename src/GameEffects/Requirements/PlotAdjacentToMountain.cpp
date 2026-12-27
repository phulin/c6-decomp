#include "GameEffects/Requirements/PlotAdjacentToMountain.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentToMountain.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238bd20
void PlotAdjacentToMountain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238bd10
const char* PlotAdjacentToMountain::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN";
}

// Linux XP2 RVA 0x238bd30
RequirementState PlotAdjacentToMountain::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    const bool matches = plot->IsMountain();
    if (matches) return IsFixedPlot() ? RequirementState::AlwaysMet : RequirementState::Met;
    return IsFixedPlot() ? RequirementState::NeverMet : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentToMountain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToMountain>> autoregPlotAdjacentToMountain;
}
