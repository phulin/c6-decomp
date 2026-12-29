#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasCounterspy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasCounterspy.h"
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
