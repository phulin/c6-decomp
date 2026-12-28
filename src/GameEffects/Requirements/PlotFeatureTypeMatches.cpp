#include "GameEffects/Requirements/PlotFeatureTypeMatches.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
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
#include "au/GameEffects/Requirements/PlotFeatureTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238cfe0
bool PlotFeatureTypeMatches::PlotRequirement_OnInitialize(const RequirementParameters & parameters) {
    m_CanBeAdded = true;
    m_eFeatureType = GameCore::FeatureTypes::NO_FEATURE;

    ArgumentProcessor args(parameters);
    const auto & featureDefinitions = GameCore::Definitions::GetFeatureDefinitions();
    m_eFeatureType = GameCore::FeatureTypes(args.GetDefinitionIndex(
        "FeatureType", featureDefinitions, UINT32_MAX));
    if (m_eFeatureType != GameCore::FeatureTypes::NO_FEATURE) {
        const auto * feature = featureDefinitions.At(static_cast<unsigned>(m_eFeatureType));
        if (feature) m_CanBeAdded = !feature->IsNaturalWonder();
    }

    auto & signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x24063a0
    auto changed = [this](const GameCore::Map::Plot::Instance *, GameCore::FeatureTypes feature) {
        OnFeaturePlacedOrRemoved(feature);
    };
    m_FeaturePlacedEventHandle = signals.OnFeaturePlaced.Subscribe(changed);
    m_FeatureRemovedEventHandle = signals.OnFeatureRemoved.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x238d260
void PlotFeatureTypeMatches::OnFeaturePlacedOrRemoved(GameCore::FeatureTypes feature) {
    if (feature == m_eFeatureType) Invalidate();
}

// Linux XP2 RVA 0x238cfa0
void PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("FeatureType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotFeatureTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTypeMatches>> autoregPlotFeatureTypeMatches;
}
