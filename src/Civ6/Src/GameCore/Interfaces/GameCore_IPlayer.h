#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IInfluenceMap1; }
namespace GameCore::Interfaces { class IPlayerCities1; }
namespace GameCore::Interfaces { class IPlayerCulture1; }
namespace GameCore::Interfaces { class IPlayerDiplomacy1; }
namespace GameCore::Interfaces { class IPlayerDistricts1; }
namespace GameCore::Interfaces { class IPlayerGreatPeoplePoints1; }
namespace GameCore::Interfaces { class IPlayerInfluence1; }
namespace GameCore::Interfaces { class IPlayerReligion1; }
namespace GameCore::Interfaces { class IPlayerTechs1; }
namespace GameCore::Interfaces { class IPlayerTrade1; }
namespace GameCore::Interfaces { class IPlayerTreasury1; }
namespace GameCore::Interfaces { class IPlayerUnits1; }
namespace GameCore::Player::Reflection { struct Constants1; }
namespace GameCore::Player::Reflection { struct Variants1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IPlayer1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d170
    static ::Types::GUID GetInterfaceId();
    virtual int GetScore() const = 0;
    virtual GameCore::EraTypes GetEra() const = 0;
    virtual GameCore::CivilizationTypes GetCivilization() const = 0;
    virtual GameCore::PlayerTypes GetID() const = 0;
    virtual GameCore::TeamTypes GetTeam() const = 0;
    virtual bool IsTurnActive() const = 0;
    virtual bool IsSimultaneousTurns() const = 0;
    virtual bool NeedsTurnActiveUpdate() const = 0;
    virtual bool PreviouslyActiveThisTurn() const = 0;
    virtual bool IsAlive() const = 0;
    virtual bool WasEverAlive() const = 0;
    virtual bool IsMajor() const = 0;
    virtual bool IsMinor() const = 0;
    virtual bool IsHuman() const = 0;
    virtual bool IsBarbarian() const = 0;
    virtual GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;
    virtual int GetFavor() const = 0;
    virtual GameCore::Interfaces::IPlayerTechs1 * EditTechs() = 0;
    virtual const GameCore::Interfaces::IPlayerTechs1 * GetTechs() const = 0;
    virtual GameCore::Interfaces::IPlayerCulture1 * EditCulture() = 0;
    virtual const GameCore::Interfaces::IPlayerCulture1 * GetCulture() const = 0;
    virtual GameCore::Interfaces::IPlayerDiplomacy1 * EditDiplomacy() = 0;
    virtual const GameCore::Interfaces::IPlayerDiplomacy1 * GetDiplomacy() const = 0;
    virtual GameCore::Interfaces::IPlayerReligion1 * EditReligion() = 0;
    virtual const GameCore::Interfaces::IPlayerReligion1 * GetReligion() const = 0;
    virtual GameCore::Interfaces::IPlayerTrade1 * EditTrade() = 0;
    virtual const GameCore::Interfaces::IPlayerTrade1 * GetTrade() const = 0;
    virtual GameCore::Interfaces::IPlayerTreasury1 * EditTreasury() = 0;
    virtual const GameCore::Interfaces::IPlayerTreasury1 * GetTreasury() const = 0;
    virtual GameCore::Interfaces::IPlayerUnits1 * EditUnits() = 0;
    virtual const GameCore::Interfaces::IPlayerUnits1 * GetUnits() const = 0;
    virtual GameCore::Interfaces::IPlayerCities1 * EditCities() = 0;
    virtual const GameCore::Interfaces::IPlayerCities1 * GetCities() const = 0;
    virtual GameCore::Interfaces::IPlayerDistricts1 * EditDistricts() = 0;
    virtual const GameCore::Interfaces::IPlayerDistricts1 * GetDistricts() const = 0;
    virtual GameCore::Interfaces::IPlayerGreatPeoplePoints1 * EditGreatPeoplePoints() = 0;
    virtual const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GetGreatPeoplePoints() const = 0;
    virtual GameCore::Interfaces::IPlayerInfluence1 * EditInfluence() = 0;
    virtual const GameCore::Interfaces::IPlayerInfluence1 * GetInfluence() const = 0;
    virtual GameCore::Interfaces::IInfluenceMap1 * EditInfluenceMap() = 0;
    virtual const GameCore::Interfaces::IInfluenceMap1 * GetInfluenceMap() const = 0;
    virtual void FillCache(GameCore::Player::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::Player::Reflection::Variants1 *, bool) const = 0;
    virtual void Push(lua_State *) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d170
inline ::Types::GUID IPlayer1::GetInterfaceId() {
    static const ::Types::GUID id = {0x40e29452, 0x498a, 0x4998, {0xbb, 0x3e, 0x5f, 0x6d, 0xf5, 0xb7, 0xd9, 0xf8}};
    return id;
}

} // namespace GameCore::Interfaces
