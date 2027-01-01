#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotTerrainClassMatches.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238fe10
const char* PlotTerrainClassMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES";
}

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
    if (!plot || static_cast<uint32_t>(m_eTerrainClass) == 0) return GameEffects::RequirementState::NeverMet;
    const auto& definitions = GameCore::Definitions::GetTerrainDefinitions();
    const auto* terrain = definitions.Find(
        static_cast<uint32_t>(plot->GetTerrainType()));
    if (terrain) {
        const auto& classes = terrain->GetTerrainClasses();
        for (auto it = classes.begin(), end = classes.end(); it != end; ++it) {
            if ((*it)->GetTerrainClassTypeHash() == static_cast<uint32_t>(m_eTerrainClass))
                return GameEffects::RequirementState::AlwaysMet;
        }
        return GameEffects::RequirementState::NeverMet;
    }
    return GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainClassMatches>> autoregPlotTerrainClassMatches;

} // namespace
