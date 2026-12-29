#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentImprovementTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/PlotAdjacentImprovementTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b5a0
void PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238b830
// Linux XP2 RVA 0x238b900
PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238b590
const char* PlotAdjacentImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238b5b0
bool PlotAdjacentImprovementTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eImprovementType = static_cast<GameCore::ImprovementTypes>(arguments.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2405a20
        [this](GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement.m_eType)));
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2405b40
        [this](GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        });
    auto onImprovementChanged =
        // Linux XP2 RVA 0x2405c60
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(onImprovementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(onImprovementChanged);
    return true;
}

// Linux XP2 RVA 0x238b960
void PlotAdjacentImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameEffects::ImprovementReference& improvement) {
    if (improvement.eImprovement == m_eImprovementType) SetState(true);
}

// Linux XP2 RVA 0x238b920
RequirementState PlotAdjacentImprovementTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    if (plot->GetImprovementType() == m_eImprovementType && !plot->IsImprovementPillaged())
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>> autoregPlotAdjacentImprovementTypeMatches;
}
