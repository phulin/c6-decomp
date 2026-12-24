#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IDistrictInterface.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IRandomInterface.hpp"
#include "GameEffects/IReligionInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "Types/guid_t.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2439e10
// Linux XP2 RVA 0x2439e20
IModifierObject::~IModifierObject() = default;

template<class Interface>
Interface* IModifierObject::QueryInterface() {
    return static_cast<Interface*>(QueryInterface(Interface::GetInterfaceTypeId(), true));
}

template<class Interface>
Interface* IModifierObject::TryQueryInterface() {
    return static_cast<Interface*>(QueryInterface(Interface::GetInterfaceTypeId(), false));
}

// Linux XP2 RVA 0x241f180
template ICityInterface* IModifierObject::QueryInterface<ICityInterface>();

// Linux XP2 RVA 0x241f270
template ITeamInterface* IModifierObject::QueryInterface<ITeamInterface>();

// Linux XP2 RVA 0x241f3a0
template IPlayerInterface* IModifierObject::QueryInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241f420
template IUnitInterface* IModifierObject::QueryInterface<IUnitInterface>();

// Linux XP2 RVA 0x241f4a0
template IProposedCombatInterface* IModifierObject::QueryInterface<IProposedCombatInterface>();

// Linux XP2 RVA 0x241f640
template IPlotInterface* IModifierObject::QueryInterface<IPlotInterface>();

// Linux XP2 RVA 0x241f680
template IPlotYieldsInterface* IModifierObject::QueryInterface<IPlotYieldsInterface>();

// Linux XP2 RVA 0x2421a20
template IGameInterface* IModifierObject::QueryInterface<IGameInterface>();

// Linux XP2 RVA 0x2423440
template IBeliefInterface* IModifierObject::QueryInterface<IBeliefInterface>();

// Linux XP2 RVA 0x2423a20
template IDistrictInterface* IModifierObject::QueryInterface<IDistrictInterface>();

// Linux XP2 RVA 0x2424fb0
template ICombatResultsInterface* IModifierObject::QueryInterface<ICombatResultsInterface>();

// Linux XP2 RVA 0x2426330
template IReligionInterface* IModifierObject::QueryInterface<IReligionInterface>();

// Linux XP2 RVA 0x2427380
template IRandomInterface* IModifierObject::QueryInterface<IRandomInterface>();

// Linux XP2 RVA 0x2427880
template IUnitDeathInterface* IModifierObject::QueryInterface<IUnitDeathInterface>();

// Linux XP2 RVA 0x2427cf0
template IAllianceInterface* IModifierObject::QueryInterface<IAllianceInterface>();

// Linux XP2 RVA 0x2427ef0
template IEmergencyInterface* IModifierObject::QueryInterface<IEmergencyInterface>();

// Linux XP2 RVA 0x2429510
template IGovernorInterface* IModifierObject::QueryInterface<IGovernorInterface>();

// Linux XP2 RVA 0x24296b0
template ITradeRouteInterface* IModifierObject::QueryInterface<ITradeRouteInterface>();

// Linux XP2 RVA 0x241ee30
template ICityInterface* IModifierObject::TryQueryInterface<ICityInterface>();

// Linux XP2 RVA 0x241ee70
template IDistrictInterface* IModifierObject::TryQueryInterface<IDistrictInterface>();

// Linux XP2 RVA 0x241eeb0
template IPlayerInterface* IModifierObject::TryQueryInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241eef0
template IUnitInterface* IModifierObject::TryQueryInterface<IUnitInterface>();

// Linux XP2 RVA 0x2424af0
template IProposedCombatInterface* IModifierObject::TryQueryInterface<IProposedCombatInterface>();

// Linux XP2 RVA 0x2424c50
template IReligionInterface* IModifierObject::TryQueryInterface<IReligionInterface>();

// Linux XP2 RVA 0x2426cc0
template IPlotInterface* IModifierObject::TryQueryInterface<IPlotInterface>();

// Linux XP2 RVA 0x2426d20
template IPlotYieldsInterface* IModifierObject::TryQueryInterface<IPlotYieldsInterface>();

// Linux XP2 RVA 0x2427810
template IUnitDeathInterface* IModifierObject::TryQueryInterface<IUnitDeathInterface>();

// Linux XP2 RVA 0x2429290
template ICombatResultsInterface* IModifierObject::TryQueryInterface<ICombatResultsInterface>();

// Linux XP2 RVA 0x242acf0
template IEmergencyInterface* IModifierObject::TryQueryInterface<IEmergencyInterface>();

// Linux XP2 RVA 0x2be2280
template IAllianceInterface* IModifierObject::TryQueryInterface<IAllianceInterface>();

} // namespace GameEffects
