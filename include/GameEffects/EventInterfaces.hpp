#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/GameEvents.hpp"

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

struct ICombatResultsInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x2424a70
    static void Construct();
};

struct IDistrictInterface : IModifierObjectInterface {
    IDistrictInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::District::Instance* EditDistrict() = 0;
    virtual const GameCore::District::Instance* GetDistrict() const = 0;
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const = 0;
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

struct IGovernorInterface : IModifierObjectInterface {
    IGovernorInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Governor::Instance* EditGovernor() = 0;
    virtual const GameCore::Governor::Instance* GetGovernor() const = 0;
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const = 0;
    virtual GameCore::GovernorTypes GetGovernorType() const = 0;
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

struct ITeamInterface : IModifierObjectInterface {
    ITeamInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::TeamTypes GetTeam() const = 0;
    virtual const GameCore::Player::List* GetTeamPlayers() const = 0;
};

struct ITradeRouteInterface {
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
    // XP2 declaration 0x242fee0
    static void Construct();
};

struct IUnitInterface : IModifierObjectInterface {
    IUnitInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Unit::Instance* EditUnit() = 0;
    virtual const GameCore::Unit::Instance* GetUnit() const = 0;
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;
};

} // namespace GameEffects
