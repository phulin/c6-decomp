#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameEffects/Requirements/PlotAdjacentFeatureTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "au/GameEffects/Requirements/PlotAdjacentFeatureTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a280
void PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238a440
// Linux XP2 RVA 0x238a4c0
PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    m_FeaturePlacedEventHandle.Unsubscribe();
    m_FeatureRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238a270
const char* PlotAdjacentFeatureTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238a290
bool PlotAdjacentFeatureTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    m_CanBeAdded = true;
    m_eFeatureType = static_cast<GameCore::FeatureTypes>(-1);

    GameEffects::ArgumentProcessor arguments(parameters);
    const auto& featureDefinitions = GameCore::Definitions::GetFeatureDefinitions();
    m_eFeatureType = static_cast<GameCore::FeatureTypes>(arguments.GetDefinitionIndex(
        "FeatureType", featureDefinitions, -1));
    if (m_eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
        const auto* feature = featureDefinitions.At(static_cast<uint32_t>(m_eFeatureType));
        if (feature) m_CanBeAdded = !feature->IsNaturalWonder();
    }

    // Linux XP2 RVA 0x2405780
    const auto onFeatureChanged = [this](const GameCore::Map::Plot::Instance*, GameCore::FeatureTypes feature) {
        OnFeaturePlacedOrRemoved(feature);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_FeaturePlacedEventHandle = signals.OnFeaturePlaced.Subscribe(onFeatureChanged);
    m_FeatureRemovedEventHandle = signals.OnFeatureRemoved.Subscribe(onFeatureChanged);
    return true;
}

// Linux XP2 RVA 0x238a510
void PlotAdjacentFeatureTypeMatches::OnFeaturePlacedOrRemoved(GameCore::FeatureTypes feature) {
    if (m_eFeatureType == feature) SetState(true);
}

// Linux XP2 RVA 0x238a4e0
RequirementState PlotAdjacentFeatureTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    if (plot->GetFeatureType() == m_eFeatureType) return RequirementState::Met;
    return m_CanBeAdded ? RequirementState::NotMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentFeatureTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>> autoregPlotAdjacentFeatureTypeMatches;
}
