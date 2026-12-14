#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::Modifiers::Events {

struct RandomInterface : ObjectInterface {
    virtual Id GetRandomValue(Id index) const = 0;
};

}

namespace GameEffects {

struct IRandomInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424990
    static void Construct();
};

struct IUnitDeathInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424a80
    static void Construct();
};

struct IAllianceInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fb80
    static void Construct();
};

struct IBeliefInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fbc0
    static void Construct();
};

struct ICityInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc20
    static void Construct();
};

struct ICombatResultsInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424a70
    static void Construct();
};

struct IDistrictInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fcb0
    static void Construct();
};

struct IEmergencyInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fd10
    static void Construct();
};

struct IGameInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424970
    static void Construct();
};

struct IGovernorInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fd80
    static void Construct();
};

struct IPlayerInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc30
    static void Construct();
};

struct IPlotInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424980
    static void Construct();
};

struct IPlotYieldsInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fed0
    static void Construct();
};

struct IProposedCombatInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242ff50
    static void Construct();
};

struct IReligionInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fbd0
    static void Construct();
};

struct ITeamInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fc40
    static void Construct();
};

struct ITradeRouteInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fee0
    static void Construct();
};

struct IUnitInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x24300f0
    static void Construct();
};

} // namespace GameEffects
