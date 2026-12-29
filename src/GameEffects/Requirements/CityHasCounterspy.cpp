#include "GameEffects/Requirements/CityHasCounterspy.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/CityHasCounterspy.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375820
void CityHasCounterspy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2375970
// Linux XP2 RVA 0x23759f0
CityHasCounterspy::~CityHasCounterspy() {
    m_OnUnitDestroyedHandle.Unsubscribe();
    m_OnUnitMovedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375810
const char* CityHasCounterspy::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_COUNTERSPY";
}

// Linux XP2 RVA 0x2375830
bool CityHasCounterspy::OnInitialize(const RequirementParameters& parameters) {
#ifdef _MSC_VER
    m_OnUnitDestroyedHandle = parameters.GameEffects.GetSignals().OnUnitDestroyed.Subscribe(
#else
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitDestroyedHandle = signals.OnUnitDestroyed.Subscribe(
#endif
        // Linux XP2 RVA 0x23fde60
        [this](const GameCore::Unit::Instance* pkUnit) {
            OnUnitDestroyed(pkUnit);
        });
#ifdef _MSC_VER
    m_OnUnitMovedHandle = parameters.GameEffects.GetSignals().OnUnitMoved.Subscribe(
#else
    m_OnUnitMovedHandle = signals.OnUnitMoved.Subscribe(
#endif
        // Linux XP2 RVA 0x23fdf40
        [this](const GameCore::Unit::Instance* pkUnit, const GameCore::PlotCoord& kFrom, const GameCore::PlotCoord& kTo) {
            OnUnitMoved(pkUnit, kFrom, kTo);
        });
    return true;
}

// Linux XP2 RVA 0x2375a10
RequirementState CityHasCounterspy::Test() {
    const auto& subject = GetSubject();
    const auto* playerView = subject->QueryInterface<IPlayerInterface>();
    const auto* cityView = subject->QueryInterface<ICityInterface>();
    if (!playerView || !cityView) return RequirementState::NotMet;
    const auto* player = playerView->GetPlayer();
    const auto* city = cityView->GetCity();
    if (!player || !city || !GameCore::Context::Globals::GetMap()) return RequirementState::NotMet;
    for (const auto& unit : player->GetUnits()) {
        if (!unit.GetDefinition()->IsSpy() || unit.IsDelayedDeath() || !unit.GetPlot()) continue;
        const auto owner = unit.GetPlot()->GetCityAttributes().GetOwningCity();
        if (owner == city->GetComponentID()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}



// Linux XP2 RVA 0x2375c30
void CityHasCounterspy::OnUnitMoved(const GameCore::Unit::Instance* unit,
                                    const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
    if (!unit) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city || unit->GetOwner() != city->GetOwner()) return;
    if (!unit->GetDefinition() || !unit->GetDefinition()->IsSpy()) return;
    if (!GameCore::Context::Globals::GetMap()) return;
    const auto* start = GameCore::Context::Globals::GetMap()->GetPlot(from);
    const auto* end = GameCore::Context::Globals::GetMap()->GetPlot(to);
    if (!start || !end) {
        Invalidate();
        return;
    }
    const bool entered = city->GetComponentID() != start->GetCityAttributes().GetOwningCity() &&
                         city->GetComponentID() == end->GetCityAttributes().GetOwningCity();
    const bool left = city->GetComponentID() == start->GetCityAttributes().GetOwningCity() &&
                      city->GetComponentID() != end->GetCityAttributes().GetOwningCity();
    if (entered || left) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasCounterspy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasCounterspy>> autoregCityHasCounterspy;
}

namespace GameEffects::Requirements {

void CityHasCounterspy::OnUnitDestroyed(const GameCore::Unit::Instance* unit) {
    if (!unit) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city || unit->GetOwner() != city->GetOwner()) return;
    if (!unit->GetDefinition() || !unit->GetDefinition()->IsSpy()) return;
    Invalidate();
}

} // namespace GameEffects::Requirements
