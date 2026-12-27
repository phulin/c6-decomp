#include "GameEffects/Requirements/PlotIsOwnerCapitalContinent.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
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
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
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
#include "au/GameEffects/Requirements/PlotIsOwnerCapitalContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e800
void PlotIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e810
RequirementState PlotIsOwnerCapitalContinent::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    const auto owner = plot->GetOwner();
    if (owner == GameCore::PlayerTypes::NO_PLAYER) return RequirementState::NotMet;

    const auto& player = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
    const auto hasCapital = player.GetCities().GetCapitalCity() != nullptr;
    const auto continent = plot->GetContinentType();
    const auto capitalContinent = player.GetCapitalContinent();
    return hasCapital && continent != capitalContinent ? RequirementState::NotMet : RequirementState::Met;
}

// Linux XP2 RVA 0x238e7f0
const char* PlotIsOwnerCapitalContinent::GetTypeName() {
    return "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT";
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotIsOwnerCapitalContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsOwnerCapitalContinent>> autoregPlotIsOwnerCapitalContinent;
}
