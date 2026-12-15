#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/GameEvents.hpp"

#include "GameCore/Player/CityID.hpp"

namespace GameEffects {

using ReligionReference = std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>;

struct IRandomInterface : IModifierObjectInterface {
    IRandomInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual int GetRandomValue(int index) const = 0;
};

struct IUnitDeathInterface : IModifierObjectInterface {
    IUnitDeathInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::UnitTypes GetVictimUnitType() const = 0;
    virtual GameCore::PlayerTypes GetVictimPlayerType() const = 0;
    virtual GameCore::UnitTypes GetKillerUnitType() const = 0;
    virtual GameCore::DistrictTypes GetKillerDistrictType() const = 0;
    virtual GameCore::PlayerTypes GetKillerPlayerType() const = 0;
    virtual int GetTurnOfDeath() const = 0;
};

struct IAllianceInterface : IModifierObjectInterface {
    IAllianceInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const AllianceReference GetAlliance() const = 0;
};

struct IBeliefInterface : IModifierObjectInterface {
    IBeliefInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const BeliefReference GetBelief() const = 0;
};

struct ICombatResultsInterface : IModifierObjectInterface {
    ICombatResultsInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::Combat::Results* GetCombatResults() const = 0;
};

struct IDistrictInterface : IModifierObjectInterface {
    IDistrictInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::District::Instance* EditDistrict() = 0;
    virtual const GameCore::District::Instance* GetDistrict() const = 0;
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const = 0;
};

struct IEmergencyInterface : IModifierObjectInterface {
    IEmergencyInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const EmergencyReference GetEmergency() const = 0;
};

struct IGovernorInterface : IModifierObjectInterface {
    IGovernorInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Governor::Instance* EditGovernor() = 0;
    virtual const GameCore::Governor::Instance* GetGovernor() const = 0;
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const = 0;
    virtual GameCore::GovernorTypes GetGovernorType() const = 0;
};

struct IPlotYieldsInterface : IModifierObjectInterface {
    IPlotYieldsInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual PlotYieldData& EditPlotYields() = 0;
    virtual const PlotYieldData& GetPlotYields() const = 0;
};

struct IReligionInterface : IModifierObjectInterface {
    IReligionInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const ReligionReference GetReligion() const = 0;
};

struct ITeamInterface : IModifierObjectInterface {
    ITeamInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::TeamTypes GetTeam() const = 0;
    virtual const GameCore::Player::List* GetTeamPlayers() const = 0;
};

struct ITradeRouteInterface : IModifierObjectInterface {
    ITradeRouteInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Trade::Route* EditRoute() = 0;
    virtual const GameCore::Trade::Route* GetRoute() const = 0;
    virtual const GameCore::Player::CityID GetOriginCity() const = 0;
    virtual const GameCore::Player::CityID GetDestinationCity() const = 0;
};

struct IUnitInterface : IModifierObjectInterface {
    IUnitInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Unit::Instance* EditUnit() = 0;
    virtual const GameCore::Unit::Instance* GetUnit() const = 0;
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;
};

} // namespace GameEffects
