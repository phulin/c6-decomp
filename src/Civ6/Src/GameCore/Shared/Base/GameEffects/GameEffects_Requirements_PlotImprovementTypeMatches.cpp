#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTypeMatches.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/PlotImprovementTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ddd0
void PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e1c0
// Linux XP2 RVA 0x238e2b0
PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
    m_UnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238ddc0
const char* PlotImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238dde0
bool PlotImprovementTypeMatches::OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    if (!plot) return false;

    const auto* unit = subject->TryQueryInterface<IUnitInterface>();
    const auto* player = subject->TryQueryInterface<IPlayerInterface>();

    GameEffects::ArgumentProcessor arguments(parameters);
    m_eImprovementType = static_cast<GameCore::ImprovementTypes>(arguments.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_bFixedPlot = plot->IsFixedLocation();
    m_ePlayer = player ? player->GetPlayerId() : static_cast<GameCore::PlayerTypes>(-1);

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2406bd0
        [this](const GameCore::Map::Plot::Instance* changedPlot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2406cb0
        [this](const GameCore::Map::Plot::Instance* changedPlot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement);
        });
    const auto changed =
        // Linux XP2 RVA 0x2406d90
        [this](GameCore::Map::Plot::Instance* changedPlot,
               GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement);
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(changed);

    if (unit) {
        m_UnitMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
            unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2406e70
            [this](GameCore::Unit::Instance*, const GameCore::PlotCoord&,
                   const GameCore::PlotCoord&) {
                Invalidate();
            });
    }
    return true;
}

// Linux XP2 RVA 0x238e3b0
void PlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x238e2d0
RequirementState PlotImprovementTypeMatches::Test() {
    const auto& subject = GetSubject();
    const auto* view = subject->QueryInterface<IPlotInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* plot = view->GetPlot();
    if (!plot) return RequirementState::NotMet;
    if (const auto* yields = subject->TryQueryInterface<IPlotYieldsInterface>()) {
        const auto type = yields->GetPlotYields().GetImprovementOverride();
        if (type != GameCore::ImprovementTypes::NO_IMPROVEMENT && type == m_eImprovementType)
            return RequirementState::Met;
    }
    if (plot->GetImprovementType() == m_eImprovementType && !plot->IsImprovementPillaged())
        return RequirementState::Met;
    return GameCore::Context::Globals::GetMap()->GetImprovementBuilder().CanEverHave(m_eImprovementType, m_ePlayer)
        ? RequirementState::NotMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTypeMatches>> autoregPlotImprovementTypeMatches;
}
