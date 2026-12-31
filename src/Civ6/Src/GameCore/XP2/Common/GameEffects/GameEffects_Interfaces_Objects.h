#pragma once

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

class IImprovementInterface : public GameEffects::IModifierObjectInterface {
public:
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::ImprovementTypes GetImprovement() const = 0;
};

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

#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameEffects {
const ::Types::guid_t IAllianceInterface_TypeId = {0x9e5242bb, 0x895d, 0x4330, {0x94, 0x49, 0x31, 0xe4, 0xd9, 0xad, 0x69, 0xfe}};

inline GameEffects::ModifierObjectInterfaceTypeId IAllianceInterface::GetInterfaceTypeId() {
    return IAllianceInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IBeliefInterface_TypeId = {0xdc58ee60, 0x2b48, 0x447d, {0xb9, 0xdf, 0xe6, 0x23, 0xa6, 0x7c, 0xa1, 0x69}};

inline ModifierObjectInterfaceTypeId IBeliefInterface::GetInterfaceTypeId() {
    return IBeliefInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t ICityInterface_TypeId = {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};

inline ModifierObjectInterfaceTypeId ICityInterface::GetInterfaceTypeId() {
    return ICityInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t ICombatResultsInterface_TypeId = {0x6258686f, 0x6965, 0x486d, {0x86, 0x55, 0xb2, 0x9c, 0xb7, 0x90, 0x63, 0x26}};

inline ModifierObjectInterfaceTypeId ICombatResultsInterface::GetInterfaceTypeId() {
    return ICombatResultsInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IDistrictInterface_TypeId = {0x3572089e, 0xa269, 0x461e, {0xbd, 0x1b, 0x80, 0x3e, 0xf6, 0xcd, 0x04, 0x4b}};

inline GameEffects::ModifierObjectInterfaceTypeId IDistrictInterface::GetInterfaceTypeId() {
    return IDistrictInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IEmergencyInterface_TypeId = {0x4bca2f4d, 0xdee8, 0x4b20, {0xaa, 0xd9, 0xaa, 0x67, 0x2c, 0x19, 0x6d, 0xa5}};

inline GameEffects::ModifierObjectInterfaceTypeId IEmergencyInterface::GetInterfaceTypeId() {
    return IEmergencyInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IGameInterface_TypeId = {0x8c5f89f4, 0x5cf8, 0x4ded, {0xa5, 0xc4, 0xdc, 0xbc, 0x1c, 0x2f, 0x51, 0x4b}};

inline ModifierObjectInterfaceTypeId IGameInterface::GetInterfaceTypeId() {
    return IGameInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IGovernorInterface_TypeId = {0xc58ed836, 0x370a, 0x4e08, {0x8a, 0x5b, 0x03, 0x23, 0xb6, 0x31, 0xb4, 0xb6}};

inline ModifierObjectInterfaceTypeId IGovernorInterface::GetInterfaceTypeId() {
    return IGovernorInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IReligionInterface_TypeId = {0x5fc363c4, 0xe394, 0x45a4, {0xa4, 0x3f, 0xed, 0x3d, 0x35, 0x08, 0xa2, 0x98}};

inline GameEffects::ModifierObjectInterfaceTypeId IReligionInterface::GetInterfaceTypeId() {
    return IReligionInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IPlayerInterface_TypeId = {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};

inline ModifierObjectInterfaceTypeId IPlayerInterface::GetInterfaceTypeId() {
    return IPlayerInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IPlotInterface_TypeId = {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};

inline ModifierObjectInterfaceTypeId IPlotInterface::GetInterfaceTypeId() {
    return IPlotInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IPlotYieldsInterface_TypeId = {0x0f636a11, 0xf075, 0x48f6, {0x8b, 0x64, 0x54, 0xce, 0x81, 0x10, 0x91, 0x9c}};

inline ModifierObjectInterfaceTypeId IPlotYieldsInterface::GetInterfaceTypeId() {
    return IPlotYieldsInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IProposedCombatInterface_TypeId = {0x270e5f73, 0xe94b, 0x4a0e, {0xba, 0x2e, 0x9c, 0x97, 0x52, 0x36, 0x8f, 0xb9}};

inline ModifierObjectInterfaceTypeId IProposedCombatInterface::GetInterfaceTypeId() {
    return IProposedCombatInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IRandomInterface_TypeId = {0x98880eb5, 0x3316, 0x4b78, {0xbe, 0x1b, 0x6a, 0x8e, 0xeb, 0x48, 0x39, 0x64}};

inline GameEffects::ModifierObjectInterfaceTypeId IRandomInterface::GetInterfaceTypeId() {
    return IRandomInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t ITeamInterface_TypeId = {0x211ebd46, 0x7dba, 0x4f44, {0x83, 0xd8, 0x2c, 0xe4, 0xc7, 0x00, 0xd5, 0x69}};

inline ModifierObjectInterfaceTypeId ITeamInterface::GetInterfaceTypeId() {
    return ITeamInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t ITradeRouteInterface_TypeId = {0x80a83c2a, 0x9b7f, 0x4ac8, {0xa7, 0xaa, 0x80, 0xe1, 0xe3, 0x57, 0x35, 0x2a}};

inline GameEffects::ModifierObjectInterfaceTypeId ITradeRouteInterface::GetInterfaceTypeId() {
    return ITradeRouteInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IUnitInterface_TypeId = {0xb3df7354, 0x0054, 0x4fa5, {0x94, 0x23, 0x32, 0x4c, 0x77, 0x04, 0xda, 0x9f}};

inline ModifierObjectInterfaceTypeId IUnitInterface::GetInterfaceTypeId() {
    return IUnitInterface_TypeId;
}
}

namespace GameEffects {
const ::Types::guid_t IUnitDeathInterface_TypeId = {0x8d36ca24, 0xb5a7, 0x4134, {0xaf, 0xef, 0x01, 0xe2, 0xcd, 0xd8, 0x59, 0xcf}};

inline GameEffects::ModifierObjectInterfaceTypeId IUnitDeathInterface::GetInterfaceTypeId() {
    return IUnitDeathInterface_TypeId;
}
}
