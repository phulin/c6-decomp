#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotHasFallout.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "au/GameEffects/Requirements/PlotHasFallout.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d650
const char * PlotHasFallout::GetTypeName() { return "REQUIREMENT_PLOT_HAS_FALLOUT"; }

// Linux XP2 RVA 0x238d660
void PlotHasFallout::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238d7b0
// Linux XP2 RVA 0x238d830
PlotHasFallout::~PlotHasFallout() {
    m_OnFalloutChangedHandle.Unsubscribe();
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d930
void PlotHasFallout::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x238d8d0
void PlotHasFallout::OnFalloutChanged(
    const GameCore::PlotCoord location,
    const int,
    const int) {
    const auto* plot = GetSubject()->TryQueryInterface<IPlotInterface>();
    if (plot && plot->GetPlotLocation() == location) Invalidate();
}

// Linux XP2 RVA 0x238d670
bool PlotHasFallout::OnInitialize(const RequirementParameters& parameters) {
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnFalloutChangedHandle = signals_.FalloutChanged.Subscribe(
        // Linux XP2 RVA 0x2406830
        [this](GameCore::PlotCoord location, int duration, int iPreventsWork) {
            OnFalloutChanged(location, duration, iPreventsWork);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals_.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2406930
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    }
    return true;
}

// Linux XP2 RVA 0x238d850
RequirementState PlotHasFallout::Test() {
    const auto* plot = GetSubject()->TryQueryInterface<IPlotInterface>();
    if (plot) {
        const auto* game = GetContext()->QueryInterface<IGameInterface>();
        if (game) {
            const auto index = plot->GetPlotIndex();
            if (game->GetGame() && GameCore::Game::Fallout::Manager::Get().HasFallout(index))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasFallout>> autoregPlotHasFallout;
}
