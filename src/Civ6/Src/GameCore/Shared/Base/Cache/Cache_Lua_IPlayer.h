#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Lua { class PlayerReference; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x279a350
    static void Register(lua_State * L);
    // XP2 declaration 0x279a5a0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x279b3f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279b920
    static const char * GetTypeName();
    // XP2 declaration 0x279b400
    static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x279b420
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x279b4a0
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    // XP2 declaration 0x279b520
    static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
protected:
    // XP2 declaration 0x279a3d0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x279ac10
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x279ac40
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x279ac80
    static int32 lGetTeam(lua_State * L);
    // XP2 declaration 0x279acb0
    static int32 lGetScore(lua_State * L);
    // XP2 declaration 0x279ace0
    static int32 lGetCategoryScore(lua_State * L);
    // XP2 declaration 0x279ad30
    static int32 lGetEra(lua_State * L);
    // XP2 declaration 0x279ad60
    static int32 lIsHuman(lua_State * L);
    // XP2 declaration 0x279ad90
    static int32 lIsAI(lua_State * L);
    // XP2 declaration 0x279aeb0
    static int32 lIsTurnActive(lua_State * L);
    // XP2 declaration 0x279aee0
    static int32 lIsTurnActiveComplete(lua_State * L);
    // XP2 declaration 0x279af10
    static int32 lCanUnreadyTurn(lua_State * L);
    // XP2 declaration 0x279adc0
    static int32 lIsAlive(lua_State * L);
    // XP2 declaration 0x279adf0
    static int32 lIsMajor(lua_State * L);
    // XP2 declaration 0x279ae20
    static int32 lIsMinor(lua_State * L);
    // XP2 declaration 0x279ae50
    static int32 lIsBarbarian(lua_State * L);
    // XP2 declaration 0x279ae80
    static int32 lWasEverAlive(lua_State * L);
    // XP2 declaration 0x279af40
    static int32 lGetTechs(lua_State * L);
    // XP2 declaration 0x279af70
    static int32 lGetResources(lua_State * L);
    // XP2 declaration 0x279afa0
    static int32 lGetCulture(lua_State * L);
    // XP2 declaration 0x279afd0
    static int32 lGetDiplomacy(lua_State * L);
    // XP2 declaration 0x279b000
    static int32 lGetDiplomaticAI(lua_State * L);
    // XP2 declaration 0x279b030
    static int32 lGetGrandStrategicAI(lua_State * L);
    // XP2 declaration 0x279b060
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x279b090
    static int32 lGetTrade(lua_State * L);
    // XP2 declaration 0x279b0c0
    static int32 lGetTreasury(lua_State * L);
    // XP2 declaration 0x279b0f0
    static int32 lGetCities(lua_State * L);
    // XP2 declaration 0x279b120
    static int32 lGetDistricts(lua_State * L);
    // XP2 declaration 0x279b150
    static int32 lGetGreatPeoplePoints(lua_State * L);
    // XP2 declaration 0x279b180
    static int32 lGetInfluence(lua_State * L);
    // XP2 declaration 0x279b1b0
    static int32 lGetInfluenceMap(lua_State * L);
    // XP2 declaration 0x279b1e0
    static int32 lGetUnits(lua_State * L);
    // XP2 declaration 0x279b210
    static int32 lGetWMDs(lua_State * L);
    // XP2 declaration 0x279b240
    static int32 lGetImprovements(lua_State * L);
    // XP2 declaration 0x279b270
    static int32 lGetStats(lua_State * L);
    // XP2 declaration 0x279b2a0
    static int32 lGetAgendaTypes(lua_State * L);
    // XP2 declaration 0x279b370
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x279b3a0
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x279b450
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L);
public:
    IPlayer();
};

// Linux XP2 RVA 0x279b580
 inline IPlayer::IPlayer() = default;

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IPlayer::GetTypeName() { return "CachePlayer"; }
}
