#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyFeature>> autoregPlotHasAnyFeature;
}
