#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotHasAnyImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/PlotHasAnyImprovement.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d280
void PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238d4e0
// Linux XP2 RVA 0x238d5b0
PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d270
const char* PlotHasAnyImprovement::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT";
}

// Linux XP2 RVA 0x238d600
void PlotHasAnyImprovement::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x238d5d0
RequirementState PlotHasAnyImprovement::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot && plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x238d290
bool PlotHasAnyImprovement::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2406480
        [this](const GameCore::Map::Plot::Instance* plot, const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2406560
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes, GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(
        // Linux XP2 RVA 0x2406640
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(
        // Linux XP2 RVA 0x2406720
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyImprovement>> autoregPlotHasAnyImprovement;
}
