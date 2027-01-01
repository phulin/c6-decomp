#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFeatureTypeMatches.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a270
const char* PlotAdjacentFeatureTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238a280
void PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x238a440
// Linux XP2 RVA 0x238a4c0
PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    m_FeaturePlacedEventHandle.Unsubscribe();
    m_FeatureRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238a4e0
RequirementState PlotAdjacentFeatureTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    if (plot->GetFeatureType() == m_eFeatureType) return RequirementState::Met;
    return m_CanBeAdded ? RequirementState::NotMet : RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238a510
void PlotAdjacentFeatureTypeMatches::OnFeaturePlacedOrRemoved(GameCore::FeatureTypes feature) {
    if (feature == m_eFeatureType) SetState(true);
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>> autoregPlotAdjacentFeatureTypeMatches;

} // namespace
