#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::modifiers::events {

struct RandomInterface : ObjectInterface {
    virtual Id GetRandomValue(Id index) const = 0;
};

struct IRandomInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424990
    static void Construct();
};
struct IUnitDeathInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424a80
    static void Construct();
};
struct IAllianceInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fb80
    static void Construct();
};
struct IBeliefInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fbc0
    static void Construct();
};
struct ICityInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc20
    static void Construct();
};
struct ICombatResultsInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424a70
    static void Construct();
};
struct IDistrictInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fcb0
    static void Construct();
};
struct IEmergencyInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fd10
    static void Construct();
};
struct IGameInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424970
    static void Construct();
};
struct IGovernorInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fd80
    static void Construct();
};
struct IPlayerInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc30
    static void Construct();
};
struct IPlotInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424980
    static void Construct();
};
struct IPlotYieldsInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fed0
    static void Construct();
};
struct IProposedCombatInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242ff50
    static void Construct();
};
struct IReligionInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fbd0
    static void Construct();
};
struct ITeamInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc40
    static void Construct();
};
struct ITradeRouteInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fee0
    static void Construct();
};
struct IUnitInterface {
    static ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x24300f0
    static void Construct();
};

} // namespace c6::modifiers::events
