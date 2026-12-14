#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference">> {
public:
    // XP2 declaration 0x2cd1aa0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd1b20
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd1cf0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd1d00
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd2530
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2560
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd25a0
    // DWARF: static int32 lGetTeam(lua_State * L);
    static int32_t lGetTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd25d0
    // DWARF: static int32 lGetCities(lua_State * L);
    static int32_t lGetCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2600
    // DWARF: static int32 lGetDistricts(lua_State * L);
    static int32_t lGetDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2630
    // DWARF: static int32 lGetUnits(lua_State * L);
    static int32_t lGetUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2660
    // DWARF: static int32 lGetTechs(lua_State * L);
    static int32_t lGetTechs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2690
    // DWARF: static int32 lGetTrade(lua_State * L);
    static int32_t lGetTrade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd26c0
    // DWARF: static int32 lGetStats(lua_State * L);
    static int32_t lGetStats(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd26f0
    // DWARF: static int32 lGetTreasury(lua_State * L);
    static int32_t lGetTreasury(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2720
    // DWARF: static int32 lGetCulture(lua_State * L);
    static int32_t lGetCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2750
    // DWARF: static int32 lGetDiplomacy(lua_State * L);
    static int32_t lGetDiplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2780
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd27b0
    // DWARF: static int32 lGetResources(lua_State * L);
    static int32_t lGetResources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd27e0
    // DWARF: static int32 lGetGreatPeoplePoints(lua_State * L);
    static int32_t lGetGreatPeoplePoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2810
    // DWARF: static int32 lGetInfluence(lua_State * L);
    static int32_t lGetInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2840
    // DWARF: static int32 lGetEras(lua_State * L);
    static int32_t lGetEras(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2870
    // DWARF: static int32 lGetAi_Diplomacy(lua_State * L);
    static int32_t lGetAi_Diplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd28a0
    // DWARF: static int32 lGetAi_Military(lua_State * L);
    static int32_t lGetAi_Military(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd28d0
    // DWARF: static int32 lGetAi_Religion(lua_State * L);
    static int32_t lGetAi_Religion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd29d0
    // DWARF: static int32 lIsInitialized(lua_State * L);
    static int32_t lIsInitialized(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2a00
    // DWARF: static int32 lIsHuman(lua_State * L);
    static int32_t lIsHuman(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2a30
    // DWARF: static int32 lIsBarbarian(lua_State * L);
    static int32_t lIsBarbarian(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2a60
    // DWARF: static int32 lIsTurnActive(lua_State * L);
    static int32_t lIsTurnActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2a90
    // DWARF: static int32 lIsTurnActiveComplete(lua_State * L);
    static int32_t lIsTurnActiveComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2ac0
    // DWARF: static int32 lIsAlive(lua_State * L);
    static int32_t lIsAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2af0
    // DWARF: static int32 lWasEverAlive(lua_State * L);
    static int32_t lWasEverAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2b20
    // DWARF: static int32 lIsMajor(lua_State * L);
    static int32_t lIsMajor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2b50
    // DWARF: static int32 lGetScore(lua_State * L);
    static int32_t lGetScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2b80
    // DWARF: static int32 lGetEra(lua_State * L);
    static int32_t lGetEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2bb0
    // DWARF: static int32 lGrantYield(lua_State * L);
    static int32_t lGrantYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2c10
    // DWARF: static int32 lGrantWMDs(lua_State * L);
    static int32_t lGrantWMDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2c60
    // DWARF: static int32 lGetWMDs(lua_State * L);
    static int32_t lGetWMDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2c90
    // DWARF: static int32 lGetScoringScenario1(lua_State * L);
    static int32_t lGetScoringScenario1(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2cc0
    // DWARF: static int32 lGetScoringScenario2(lua_State * L);
    static int32_t lGetScoringScenario2(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2cf0
    // DWARF: static int32 lGetScoringScenario3(lua_State * L);
    static int32_t lGetScoringScenario3(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2d20
    // DWARF: static int32 lChangeScoringScenario1(lua_State * L);
    static int32_t lChangeScoringScenario1(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2d60
    // DWARF: static int32 lChangeScoringScenario2(lua_State * L);
    static int32_t lChangeScoringScenario2(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2da0
    // DWARF: static int32 lChangeScoringScenario3(lua_State * L);
    static int32_t lChangeScoringScenario3(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2de0
    // DWARF: static int32 lSetScoringScenario1(lua_State * L);
    static int32_t lSetScoringScenario1(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2e30
    // DWARF: static int32 lSetScoringScenario2(lua_State * L);
    static int32_t lSetScoringScenario2(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2e80
    // DWARF: static int32 lSetScoringScenario3(lua_State * L);
    static int32_t lSetScoringScenario3(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2ed0
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2f00
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd2fd0
    // DWARF: static int32 lAttachModifierByID(lua_State * L);
    static int32_t lAttachModifierByID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd3110
    // DWARF: static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    static void PushPlayer(xp2::Type<"lua_State"> * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3190
    // DWARF: static const GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    static const GameCore::Player::Instance * GetPlayerInstance(xp2::Type<"lua_State"> * L, int iIndex);
    // XP2 declaration 0x2cd3220
    // DWARF: static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
    static GameCore::PlayerTypes GetPlayerID(xp2::Type<"lua_State"> * L, int iIndex);
    // XP2 declaration 0x2cd3280
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd32b0
    IPlayer();
    // XP2 declaration 0x2cd33b0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
