#include "GameEffects/Requirements/PlotTerrainClassMatches.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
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
#include "au/GameEffects/Requirements/PlotTerrainClassMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238fe20
void PlotTerrainClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("PlotTerrainClassMatches");
    info.Description("Determine if the terrain type of the subject plot is a member of the specified terrain class.");
    info.Argument("TerrainClass")
        .Description("The terrain class expected.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_TERRAIN_CLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x238fe10
const char* PlotTerrainClassMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES";
}

// Linux XP2 RVA 0x238fe90
bool PlotTerrainClassMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_eTerrainClass = GameCore::TerrainClassTypes(args.GetDefinitionHash(
        "TerrainClass", GameCore::Definitions::GetTerrainClassDefinitions(), 0));
    return true;
}

// Linux XP2 RVA 0x238ff00
GameEffects::RequirementState PlotTerrainClassMatches::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    if (!plot || static_cast<uint32_t>(m_eTerrainClass) == 0)
        return GameEffects::RequirementState::NeverMet;

    const auto* terrain = GameCore::Definitions::GetTerrainDefinitions().Find(
        static_cast<uint32_t>(plot->GetTerrainType()));
    if (!terrain) return GameEffects::RequirementState::NeverMet;

    const auto& classes = terrain->GetTerrainClasses();
    for (auto it = classes.begin(), end = classes.end(); it != end; ++it) {
        if ((*it)->GetTerrainClassTypeHash() == static_cast<uint32_t>(m_eTerrainClass))
            return GameEffects::RequirementState::AlwaysMet;
    }
    return GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotTerrainClassMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainClassMatches>> autoregPlotTerrainClassMatches;
}
