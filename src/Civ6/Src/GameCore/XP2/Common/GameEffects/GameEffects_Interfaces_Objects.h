#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class IAllianceInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2561e60
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::AllianceReference GetAlliance() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IBeliefInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24d1530
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::BeliefReference GetBelief() const = 0;
};

} // namespace GameEffects

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class ComponentID; }

namespace GameEffects {

class ICityInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24569c0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::City::Instance * EditCity() = 0;
    virtual const GameCore::City::Instance * GetCity() const = 0;
    virtual GameCore::Player::ComponentID GetCityComponentId() const = 0;
};

} // namespace GameEffects

namespace GameCore::Combat { class Results; }

namespace GameEffects {

class ICombatResultsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x245cd80
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::Combat::Results * GetCombatResults() const = 0;
};

} // namespace GameEffects

namespace GameCore::District { class Instance; }
namespace GameCore::Player { class ComponentID; }

namespace GameEffects {

class IDistrictInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24569e0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::District::Instance * EditDistrict() = 0;
    virtual const GameCore::District::Instance * GetDistrict() const = 0;
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IEmergencyInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x25672b0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::EmergencyReference GetEmergency() const = 0;
};

} // namespace GameEffects

namespace GameCore::Game { class Instance; }

namespace GameEffects {

class IGameInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2459c00
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Game::Instance * EditGame() = 0;
    virtual const GameCore::Game::Instance * GetGame() const = 0;
};

} // namespace GameEffects

namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameEffects {

class IGovernorInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2583550
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Governor::Instance * EditGovernor() = 0;
    virtual const GameCore::Governor::Instance * GetGovernor() const = 0;
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const = 0;
    virtual GameCore::GovernorTypes GetGovernorType() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IImprovementInterface : public GameEffects::IModifierObjectInterface {
public:
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::ImprovementTypes GetImprovement() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IReligionInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24fee20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::ReligionReference GetReligion() const = 0;
};

} // namespace GameEffects

namespace GameCore::Player { class Instance; }

namespace GameEffects {

class IPlayerInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2456a00
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Player::Instance * EditPlayer() = 0;
    virtual const GameCore::Player::Instance * GetPlayer() const = 0;
    virtual const GameCore::PlayerTypes GetPlayerId() const = 0;
};

} // namespace GameEffects

namespace GameCore { struct PlotCoord; }

namespace GameEffects {

class IPlotInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24652c0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::PlotReference GetPlot() const = 0;
    virtual const GameEffects::PlotIndex GetPlotIndex() const = 0;
    virtual const GameCore::PlotCoord GetPlotLocation() const = 0;
    virtual bool IsFixedLocation() const = 0;
};

} // namespace GameEffects

namespace GameEffects { class PlotYieldData; }

namespace GameEffects {

class IPlotYieldsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2459c20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameEffects::PlotYieldData & EditPlotYields() = 0;
    virtual const GameEffects::PlotYieldData & GetPlotYields() const = 0;
};

} // namespace GameEffects

namespace GameEffects { struct ProposedCombat; }

namespace GameEffects {

class IProposedCombatInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2462910
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameEffects::ProposedCombat * EditCombat() = 0;
    virtual const GameEffects::ProposedCombat * GetCombat() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IRandomInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x254e760
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual int GetRandomValue(int) const = 0;
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameEffects {

class ITeamInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x245d690
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::TeamTypes GetTeam() const = 0;
    virtual const GameCore::Player::List * GetTeamPlayers() const = 0;
};

} // namespace GameEffects

namespace GameCore::Player { class CityID; }
namespace GameCore::Trade { class Route; }

namespace GameEffects {

class ITradeRouteInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x25a3b60
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Trade::Route * EditRoute() = 0;
    virtual const GameCore::Trade::Route * GetRoute() const = 0;
    virtual const GameCore::Player::CityID GetOriginCity() const = 0;
    virtual const GameCore::Player::CityID GetDestinationCity() const = 0;
};

} // namespace GameEffects

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

namespace GameEffects {

class IUnitInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2456a20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Unit::Instance * EditUnit() = 0;
    virtual const GameCore::Unit::Instance * GetUnit() const = 0;
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;
};

} // namespace GameEffects

namespace GameEffects {

class IUnitDeathInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2556550
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::UnitTypes GetVictimUnitType() const = 0;
    virtual const GameCore::PlayerTypes GetVictimPlayerType() const = 0;
    virtual const GameCore::UnitTypes GetKillerUnitType() const = 0;
    virtual const GameCore::DistrictTypes GetKillerDistrictType() const = 0;
    virtual const GameCore::PlayerTypes GetKillerPlayerType() const = 0;
    virtual const int GetTurnOfDeath() const = 0;
};

} // namespace GameEffects
