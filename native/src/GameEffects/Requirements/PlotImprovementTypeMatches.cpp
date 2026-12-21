#include "GameEffects/Requirements/PlotImprovementTypeMatches.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ddd0
void PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e1c0
// Linux XP2 RVA 0x238e2b0
PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
    m_UnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238ddc0
const char* PlotImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238e3b0
void PlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x238e2d0
RequirementState PlotImprovementTypeMatches::Test() {
    const auto& subject = GetSubject();
    const auto* view = subject->QueryInterface<IPlotInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* plot = view->GetPlot();
    if (!plot) return RequirementState::NotMet;
    if (const auto* yields = subject->TryQueryInterface<IPlotYieldsInterface>()) {
        const auto type = yields->GetPlotYields().GetImprovementOverride();
        if (type != GameCore::ImprovementTypes::NO_IMPROVEMENT && type == m_eImprovementType)
            return RequirementState::Met;
    }
    if (plot->GetImprovementType() == m_eImprovementType && !plot->IsImprovementPillaged())
        return RequirementState::Met;
    return GameCore::Context::Globals::GetMap()->GetImprovementBuilder().CanEverHave(m_eImprovementType, m_ePlayer)
        ? RequirementState::NotMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements
