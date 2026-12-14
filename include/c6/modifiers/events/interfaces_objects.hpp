#pragma once

#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::modifiers::events {

struct RandomInterface : ObjectInterface {
    virtual Id GetRandomValue(Id index) const = 0;
};

struct IRandomInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IUnitDeathInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IAllianceInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IBeliefInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ICityInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ICombatResultsInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IDistrictInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IEmergencyInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IGameInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IGovernorInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlayerInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlotInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlotYieldsInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IProposedCombatInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IReligionInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ITeamInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ITradeRouteInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IUnitInterface { static ObjectTypeId GetInterfaceTypeId(); };

} // namespace c6::modifiers::events
