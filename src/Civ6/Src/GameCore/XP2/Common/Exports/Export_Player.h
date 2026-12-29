#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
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
namespace GameCore::Player { class Instance; }
namespace GameCore::Player::Reflection { struct Constants1; }
namespace GameCore::Player::Reflection { struct Variants1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Player : public GameCore::Interfaces::IPlayer1 {
protected:
    GameCore::Player::Instance * m_pkPlayer;
    const GameCore::Cache::Player::Instance * m_pkCachePlayer;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8c2e0
    Player(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2c8c340
    Player(const GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x2c8c380
    ~Player();
    // XP2 declaration 0x2c8c3c0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8c560
    virtual int GetScore() const;
    // XP2 declaration 0x2c8c580
    virtual GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2c8c5a0
    virtual GameCore::CivilizationTypes GetCivilization() const;
    // XP2 declaration 0x2c8c5c0
    virtual GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x2c8c5e0
    virtual GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x2c8c600
    virtual bool IsTurnActive() const;
    // XP2 declaration 0x2c8c620
    virtual bool IsSimultaneousTurns() const;
    // XP2 declaration 0x2c8c640
    virtual bool NeedsTurnActiveUpdate() const;
    // XP2 declaration 0x2c8c660
    virtual bool PreviouslyActiveThisTurn() const;
    // XP2 declaration 0x2c8c680
    virtual bool IsAlive() const;
    // XP2 declaration 0x2c8c6a0
    virtual bool WasEverAlive() const;
    // XP2 declaration 0x2c8c6c0
    virtual bool IsMajor() const;
    // XP2 declaration 0x2c8c6e0
    virtual bool IsMinor() const;
    // XP2 declaration 0x2c8c700
    virtual bool IsHuman() const;
    // XP2 declaration 0x2c8c720
    virtual bool IsBarbarian() const;
    // XP2 declaration 0x2c8c740
    virtual GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2c8c770
    virtual GameCore::FixedPoint GetGoldBalance() const;
    // XP2 declaration 0x2c8c7b0
    virtual GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x2c8c7f0
    virtual int GetFavor() const;
    // XP2 declaration 0x2c8c810
    virtual GameCore::Interfaces::IPlayerTechs1 * EditTechs();
    // XP2 declaration 0x2c8c860
    virtual const GameCore::Interfaces::IPlayerTechs1 * GetTechs() const;
    // XP2 declaration 0x2c8c8d0
    virtual GameCore::Interfaces::IPlayerCulture1 * EditCulture();
    // XP2 declaration 0x2c8c920
    virtual const GameCore::Interfaces::IPlayerCulture1 * GetCulture() const;
    // XP2 declaration 0x2c8c990
    virtual GameCore::Interfaces::IPlayerDiplomacy1 * EditDiplomacy();
    // XP2 declaration 0x2c8c9e0
    virtual const GameCore::Interfaces::IPlayerDiplomacy1 * GetDiplomacy() const;
    // XP2 declaration 0x2c8cbd0
    virtual GameCore::Interfaces::IPlayerReligion1 * EditReligion();
    // XP2 declaration 0x2c8cc20
    virtual const GameCore::Interfaces::IPlayerReligion1 * GetReligion() const;
    // XP2 declaration 0x2c8ca50
    virtual GameCore::Interfaces::IPlayerTrade1 * EditTrade();
    // XP2 declaration 0x2c8caa0
    virtual const GameCore::Interfaces::IPlayerTrade1 * GetTrade() const;
    // XP2 declaration 0x2c8cb10
    virtual GameCore::Interfaces::IPlayerTreasury1 * EditTreasury();
    // XP2 declaration 0x2c8cb60
    virtual const GameCore::Interfaces::IPlayerTreasury1 * GetTreasury() const;
    // XP2 declaration 0x2c8cc90
    virtual GameCore::Interfaces::IPlayerUnits1 * EditUnits();
    // XP2 declaration 0x2c8cce0
    virtual const GameCore::Interfaces::IPlayerUnits1 * GetUnits() const;
    // XP2 declaration 0x2c8cd50
    virtual GameCore::Interfaces::IPlayerCities1 * EditCities();
    // XP2 declaration 0x2c8cda0
    virtual const GameCore::Interfaces::IPlayerCities1 * GetCities() const;
    // XP2 declaration 0x2c8ce10
    virtual GameCore::Interfaces::IPlayerDistricts1 * EditDistricts();
    // XP2 declaration 0x2c8ce60
    virtual const GameCore::Interfaces::IPlayerDistricts1 * GetDistricts() const;
    // XP2 declaration 0x2c8ced0
    virtual GameCore::Interfaces::IPlayerGreatPeoplePoints1 * EditGreatPeoplePoints();
    // XP2 declaration 0x2c8cf20
    virtual const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GetGreatPeoplePoints() const;
    // XP2 declaration 0x2c8cf90
    virtual GameCore::Interfaces::IPlayerInfluence1 * EditInfluence();
    // XP2 declaration 0x2c8cfe0
    virtual const GameCore::Interfaces::IPlayerInfluence1 * GetInfluence() const;
    // XP2 declaration 0x2c8d050
    virtual GameCore::Interfaces::IInfluenceMap1 * EditInfluenceMap();
    // XP2 declaration 0x2c8d0a0
    virtual const GameCore::Interfaces::IInfluenceMap1 * GetInfluenceMap() const;
    // XP2 declaration 0x2c8d110
    virtual void FillCache(GameCore::Player::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c8d120
    virtual void FillCache(GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c8d130
    virtual void Push(lua_State * L) const;
protected:
    // XP2 declaration 0x2c8c550
    virtual void Destroy();
    // XP2 declaration 0x2c8d190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8d200
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8c2c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8c2d0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void Player::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline Player::~Player() {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}
}
namespace GameCore::Exports {
inline unsigned int Player::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
