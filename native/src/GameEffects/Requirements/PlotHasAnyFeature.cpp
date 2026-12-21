#include "GameEffects/Requirements/PlotHasAnyFeature.hpp"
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

// Linux XP2 RVA 0x23c7100
void PlotHasAnyFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7410
// Linux XP2 RVA 0x23c7490
PlotHasAnyFeature::~PlotHasAnyFeature() {
    m_FeaturePlacedHandle.Unsubscribe();
    m_FeatureRemovedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c70f0
const char* PlotHasAnyFeature::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_FEATURE";
}

// Linux XP2 RVA 0x23c74e0
void PlotHasAnyFeature::OnFeatureChanged(const GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x23c74b0
RequirementState PlotHasAnyFeature::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot && plot->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
