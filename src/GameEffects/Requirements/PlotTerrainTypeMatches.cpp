#include "GameEffects/Requirements/PlotTerrainTypeMatches.hpp"
#include "GameCore/Definitions/Functions.hpp"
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
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/PlotTerrainTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ffc0
void PlotTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238ffb0
const char* PlotTerrainTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238ffd0
bool PlotTerrainTypeMatches::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eTerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2390040
RequirementState PlotTerrainTypeMatches::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot && plot->GetTerrainType() == m_eTerrainType)
        return RequirementState::AlwaysMet;
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotTerrainTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainTypeMatches>> autoregPlotTerrainTypeMatches;
}
