#include "GameEffects/Requirements/PlotAdjacentBuildingTypeMatches.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389e70
void PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Is there an adjacent plot that contains the specified building?");
    info.Argument("BuildingType")
        .ArgumentType("database")
        .DatabaseKind("KIND_BUILDING")
        .IsRequired();
}

// Linux XP2 RVA 0x238a0d0
// Linux XP2 RVA 0x238a180
PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    m_BuildingConstructedEventHandle.Unsubscribe();
    m_BuildingDestroyedEventHandle.Unsubscribe();
    m_BuildingPillagedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2389e60
const char* PlotAdjacentBuildingTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES";
}

} // namespace GameEffects::Requirements
