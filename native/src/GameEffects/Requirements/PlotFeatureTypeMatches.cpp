#include "GameEffects/Requirements/PlotFeatureTypeMatches.hpp"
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

// Linux XP2 RVA 0x238cfa0
void PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
}

// Linux XP2 RVA 0x238d190
// Linux XP2 RVA 0x238d210
PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    m_FeaturePlacedEventHandle.Unsubscribe();
    m_FeatureRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238cf90
const char* PlotFeatureTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238d230
RequirementState PlotFeatureTypeMatches::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot->GetFeatureType() == m_eFeatureType) return RequirementState::Met;
    return m_CanBeAdded ? RequirementState::NotMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements
