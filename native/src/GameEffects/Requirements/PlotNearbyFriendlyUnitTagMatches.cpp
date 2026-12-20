#include "GameEffects/Requirements/PlotNearbyFriendlyUnitTagMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7c00
void PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7e90
// Linux XP2 RVA 0x23c7f00
PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c7bf0
const char* PlotNearbyFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES";
}

} // namespace GameEffects::Requirements
