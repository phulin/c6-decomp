#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotFeatureTagMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

    // Linux XP2 RVA 0x24062c0
    auto featureChanged = [this](const GameCore::Map::Plot::Instance *, GameCore::FeatureTypes) {
        OnFeaturePlacedOrRemoved();
    };
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTagMatches>> autoregPlotFeatureTagMatches;
}
