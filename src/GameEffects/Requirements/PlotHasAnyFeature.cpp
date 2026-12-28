#include "GameEffects/Requirements/PlotHasAnyFeature.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/Instance.inl"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/PlotHasAnyFeature.cpp.h"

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

// Linux XP2 RVA 0x23c7110
bool PlotHasAnyFeature::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters& parameters) {
    std::weak_ptr<PlotHasAnyFeature> weak =
        std::static_pointer_cast<PlotHasAnyFeature>(shared_from_this());
    auto onFeaturePlaced =
        // Linux XP2 RVA 0x2418310
        [weak](const GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
            if (const auto self = weak.lock()) self->OnFeatureChanged(plot, feature);
        };
    auto onFeatureRemoved =
        // Linux XP2 RVA 0x24184b0
        [weak](const GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
            if (const auto self = weak.lock()) self->OnFeatureChanged(plot, feature);
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_FeaturePlacedHandle = signals.OnFeaturePlaced.Subscribe(onFeaturePlaced);
    m_FeatureRemovedHandle = signals.OnFeatureRemoved.Subscribe(onFeatureRemoved);
    return true;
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotHasAnyFeature.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyFeature>> autoregPlotHasAnyFeature;
}
