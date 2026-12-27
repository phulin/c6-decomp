#include "GameEffects/Requirements/PlotFeatureTagMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/PlotFeatureTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238cc60
void PlotFeatureTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238cf80
void PlotFeatureTagMatches::OnFeaturePlacedOrRemoved() {
    Invalidate();
}

// Linux XP2 RVA 0x238ce70
// Linux XP2 RVA 0x238cf00
PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    m_FeaturePlacedEventHandle.Unsubscribe();
    m_FeatureRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238cc50
const char* PlotFeatureTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES";
}

// Linux XP2 RVA 0x238cc70
bool PlotFeatureTagMatches::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Tag = arguments.GetStringValue("Tag", "");

    auto & signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x24062c0
    auto featureChanged = [this](const GameCore::Map::Plot::Instance *, GameCore::FeatureTypes) {
        OnFeaturePlacedOrRemoved();
    };
    m_FeaturePlacedEventHandle = signals.OnFeaturePlaced.Subscribe(featureChanged);
    m_FeatureRemovedEventHandle = signals.OnFeatureRemoved.Subscribe(featureChanged);
    return true;
}

// Linux XP2 RVA 0x238cf20
GameEffects::RequirementState PlotFeatureTagMatches::TestPlot(const GameCore::Map::Plot::Instance * plot) {
    const auto featureType = plot->GetFeatureType();
    if (featureType == GameCore::FeatureTypes::NO_FEATURE) return GameEffects::RequirementState::NotMet;

    const auto * feature = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<unsigned int>(featureType));
    if (!feature) return GameEffects::RequirementState::NotMet;

    const auto featureHash = feature->GetTypeHash();
    return GameCore::Context::Globals::GetTags()->HasTag(featureHash, m_Tag)
        ? GameEffects::RequirementState::Met
        : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotFeatureTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTagMatches>> autoregPlotFeatureTagMatches;
}
