#include "GameEffects/Requirements/PlotHasFallout.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotHasFallout.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasFallout>> autoregPlotHasFallout;
}
