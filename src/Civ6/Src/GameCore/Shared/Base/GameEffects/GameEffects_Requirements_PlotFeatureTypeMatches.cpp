#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotFeatureTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

    // Linux XP2 RVA 0x24063a0
    auto changed = [this](const GameCore::Map::Plot::Instance *, GameCore::FeatureTypes feature) {
        OnFeaturePlacedOrRemoved(feature);
    };
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTypeMatches>> autoregPlotFeatureTypeMatches;
}
