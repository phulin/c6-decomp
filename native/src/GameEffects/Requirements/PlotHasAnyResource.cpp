#include "GameEffects/Requirements/PlotHasAnyResource.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7540
void PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7970
// Linux XP2 RVA 0x23c7a20
PlotHasAnyResource::~PlotHasAnyResource() {
    m_PlotAnnexedHandle.Unsubscribe();
    m_ResourceHarvestedHandle.Unsubscribe();
    m_PlayerResourcesPlotVisibilityChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c7530
const char* PlotHasAnyResource::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_RESOURCE";
}

// Linux XP2 RVA 0x23c7ab0
void PlotHasAnyResource::OnResourceChanged(GameCore::Map::Plot::Instance * plot) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x23c7b00
void PlotHasAnyResource::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements
