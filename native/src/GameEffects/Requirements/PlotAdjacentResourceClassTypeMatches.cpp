#include "GameEffects/Requirements/PlotAdjacentResourceClassTypeMatches.hpp"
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

// Linux XP2 RVA 0x238bc40
void PlotAdjacentResourceClassTypeMatches::OnResourceHarvested(GameCore::ResourceTypes) {
    Invalidate();
}

} // namespace GameEffects::Requirements
