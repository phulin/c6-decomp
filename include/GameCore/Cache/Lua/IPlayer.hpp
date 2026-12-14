#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x279a350
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x279a3d0
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x279a5a0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x279ac10
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x279ac40
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x279ac80
    static int32_t lGetTeam(lua_State * L);
    // XP2 declaration 0x279acb0
    static int32_t lGetScore(lua_State * L);
    // XP2 declaration 0x279ace0
    static int32_t lGetCategoryScore(lua_State * L);
    // XP2 declaration 0x279ad30
    static int32_t lGetEra(lua_State * L);
    // XP2 declaration 0x279ad60
    static int32_t lIsHuman(lua_State * L);
    // XP2 declaration 0x279ad90
    static int32_t lIsAI(lua_State * L);
    // XP2 declaration 0x279adc0
    static int32_t lIsAlive(lua_State * L);
    // XP2 declaration 0x279adf0
    static int32_t lIsMajor(lua_State * L);
    // XP2 declaration 0x279ae20
    static int32_t lIsMinor(lua_State * L);
    // XP2 declaration 0x279ae50
    static int32_t lIsBarbarian(lua_State * L);
    // XP2 declaration 0x279ae80
    static int32_t lWasEverAlive(lua_State * L);
    // XP2 declaration 0x279aeb0
    static int32_t lIsTurnActive(lua_State * L);
    // XP2 declaration 0x279aee0
    static int32_t lIsTurnActiveComplete(lua_State * L);
    // XP2 declaration 0x279af10
    static int32_t lCanUnreadyTurn(lua_State * L);
    // XP2 declaration 0x279af40
    static int32_t lGetTechs(lua_State * L);
    // XP2 declaration 0x279af70
    static int32_t lGetResources(lua_State * L);
    // XP2 declaration 0x279afa0
    static int32_t lGetCulture(lua_State * L);
    // XP2 declaration 0x279afd0
    static int32_t lGetDiplomacy(lua_State * L);
    // XP2 declaration 0x279b000
    static int32_t lGetDiplomaticAI(lua_State * L);
    // XP2 declaration 0x279b030
    static int32_t lGetGrandStrategicAI(lua_State * L);
    // XP2 declaration 0x279b060
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x279b090
    static int32_t lGetTrade(lua_State * L);
    // XP2 declaration 0x279b0c0
    static int32_t lGetTreasury(lua_State * L);
    // XP2 declaration 0x279b0f0
    static int32_t lGetCities(lua_State * L);
    // XP2 declaration 0x279b120
    static int32_t lGetDistricts(lua_State * L);
    // XP2 declaration 0x279b150
    static int32_t lGetGreatPeoplePoints(lua_State * L);
    // XP2 declaration 0x279b180
    static int32_t lGetInfluence(lua_State * L);
    // XP2 declaration 0x279b1b0
    static int32_t lGetInfluenceMap(lua_State * L);
    // XP2 declaration 0x279b1e0
    static int32_t lGetUnits(lua_State * L);
    // XP2 declaration 0x279b210
    static int32_t lGetWMDs(lua_State * L);
    // XP2 declaration 0x279b240
    static int32_t lGetImprovements(lua_State * L);
    // XP2 declaration 0x279b270
    static int32_t lGetStats(lua_State * L);
    // XP2 declaration 0x279b2a0
    static int32_t lGetAgendaTypes(lua_State * L);
    // XP2 declaration 0x279b370
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x279b3a0
    static int32_t lGetProperties(lua_State * L);
public:
    // Linux XP2 RVA 0x279b3f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x279b400
    static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x279b420
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x279b450
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L);
public:
    // XP2 declaration 0x279b4a0
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    // XP2 declaration 0x279b520
    static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
    // XP2 declaration 0x279b580
    IPlayer();
    // Linux XP2 RVA 0x279b920
    static const char* GetTypeName() { return "CachePlayer"; }
};

} // namespace GameCore::Cache::Lua
