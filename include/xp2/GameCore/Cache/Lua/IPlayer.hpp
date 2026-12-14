#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference">> {
public:
    // XP2 declaration 0x279a350
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x279a3d0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279a5a0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x279ac10
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ac40
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ac80
    // DWARF: static int32 lGetTeam(lua_State * L);
    static int32_t lGetTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279acb0
    // DWARF: static int32 lGetScore(lua_State * L);
    static int32_t lGetScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ace0
    // DWARF: static int32 lGetCategoryScore(lua_State * L);
    static int32_t lGetCategoryScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ad30
    // DWARF: static int32 lGetEra(lua_State * L);
    static int32_t lGetEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ad60
    // DWARF: static int32 lIsHuman(lua_State * L);
    static int32_t lIsHuman(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ad90
    // DWARF: static int32 lIsAI(lua_State * L);
    static int32_t lIsAI(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279adc0
    // DWARF: static int32 lIsAlive(lua_State * L);
    static int32_t lIsAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279adf0
    // DWARF: static int32 lIsMajor(lua_State * L);
    static int32_t lIsMajor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ae20
    // DWARF: static int32 lIsMinor(lua_State * L);
    static int32_t lIsMinor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ae50
    // DWARF: static int32 lIsBarbarian(lua_State * L);
    static int32_t lIsBarbarian(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ae80
    // DWARF: static int32 lWasEverAlive(lua_State * L);
    static int32_t lWasEverAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279aeb0
    // DWARF: static int32 lIsTurnActive(lua_State * L);
    static int32_t lIsTurnActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279aee0
    // DWARF: static int32 lIsTurnActiveComplete(lua_State * L);
    static int32_t lIsTurnActiveComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279af10
    // DWARF: static int32 lCanUnreadyTurn(lua_State * L);
    static int32_t lCanUnreadyTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279af40
    // DWARF: static int32 lGetTechs(lua_State * L);
    static int32_t lGetTechs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279af70
    // DWARF: static int32 lGetResources(lua_State * L);
    static int32_t lGetResources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279afa0
    // DWARF: static int32 lGetCulture(lua_State * L);
    static int32_t lGetCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279afd0
    // DWARF: static int32 lGetDiplomacy(lua_State * L);
    static int32_t lGetDiplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b000
    // DWARF: static int32 lGetDiplomaticAI(lua_State * L);
    static int32_t lGetDiplomaticAI(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b030
    // DWARF: static int32 lGetGrandStrategicAI(lua_State * L);
    static int32_t lGetGrandStrategicAI(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b060
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b090
    // DWARF: static int32 lGetTrade(lua_State * L);
    static int32_t lGetTrade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b0c0
    // DWARF: static int32 lGetTreasury(lua_State * L);
    static int32_t lGetTreasury(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b0f0
    // DWARF: static int32 lGetCities(lua_State * L);
    static int32_t lGetCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b120
    // DWARF: static int32 lGetDistricts(lua_State * L);
    static int32_t lGetDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b150
    // DWARF: static int32 lGetGreatPeoplePoints(lua_State * L);
    static int32_t lGetGreatPeoplePoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b180
    // DWARF: static int32 lGetInfluence(lua_State * L);
    static int32_t lGetInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b1b0
    // DWARF: static int32 lGetInfluenceMap(lua_State * L);
    static int32_t lGetInfluenceMap(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b1e0
    // DWARF: static int32 lGetUnits(lua_State * L);
    static int32_t lGetUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b210
    // DWARF: static int32 lGetWMDs(lua_State * L);
    static int32_t lGetWMDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b240
    // DWARF: static int32 lGetImprovements(lua_State * L);
    static int32_t lGetImprovements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b270
    // DWARF: static int32 lGetStats(lua_State * L);
    static int32_t lGetStats(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b2a0
    // DWARF: static int32 lGetAgendaTypes(lua_State * L);
    static int32_t lGetAgendaTypes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b370
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b3a0
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279b3f0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279b400
    // DWARF: static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    static void PushPlayer(xp2::Type<"lua_State"> * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x279b420
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x279b450
    // DWARF: static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L);
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279b4a0
    // DWARF: static const GameCore::Cache::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    static const GameCore::Cache::Player::Instance * GetPlayerInstance(xp2::Type<"lua_State"> * L, int iIndex);
    // XP2 declaration 0x279b520
    // DWARF: static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
    static GameCore::PlayerTypes GetPlayerID(xp2::Type<"lua_State"> * L, int iIndex);
    // XP2 declaration 0x279b580
    IPlayer();
    // XP2 declaration 0x279b920
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
