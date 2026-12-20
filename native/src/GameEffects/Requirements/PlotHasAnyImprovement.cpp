#include "GameEffects/Requirements/PlotHasAnyImprovement.hpp"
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

// Linux XP2 RVA 0x238d280
void PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238d4e0
// Linux XP2 RVA 0x238d5b0
PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d270
const char* PlotHasAnyImprovement::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT";
}

// Linux XP2 RVA 0x238d600
void PlotHasAnyImprovement::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements
