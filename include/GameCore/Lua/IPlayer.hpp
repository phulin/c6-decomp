#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x2cd1aa0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cd1b20
    static int pRegister(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd1cf0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cd1d00
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd2530
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2cd2560
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cd25a0
    static int32_t lGetTeam(lua_State * L);
    // XP2 declaration 0x2cd25d0
    static int32_t lGetCities(lua_State * L);
    // XP2 declaration 0x2cd2600
    static int32_t lGetDistricts(lua_State * L);
    // XP2 declaration 0x2cd2630
    static int32_t lGetUnits(lua_State * L);
    // XP2 declaration 0x2cd2660
    static int32_t lGetTechs(lua_State * L);
    // XP2 declaration 0x2cd2690
    static int32_t lGetTrade(lua_State * L);
    // XP2 declaration 0x2cd26c0
    static int32_t lGetStats(lua_State * L);
    // XP2 declaration 0x2cd26f0
    static int32_t lGetTreasury(lua_State * L);
    // XP2 declaration 0x2cd2720
    static int32_t lGetCulture(lua_State * L);
    // XP2 declaration 0x2cd2750
    static int32_t lGetDiplomacy(lua_State * L);
    // XP2 declaration 0x2cd2780
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2cd27b0
    static int32_t lGetResources(lua_State * L);
    // XP2 declaration 0x2cd27e0
    static int32_t lGetGreatPeoplePoints(lua_State * L);
    // XP2 declaration 0x2cd2810
    static int32_t lGetInfluence(lua_State * L);
    // XP2 declaration 0x2cd2840
    static int32_t lGetEras(lua_State * L);
    // XP2 declaration 0x2cd2870
    static int32_t lGetAi_Diplomacy(lua_State * L);
    // XP2 declaration 0x2cd28a0
    static int32_t lGetAi_Military(lua_State * L);
    // XP2 declaration 0x2cd28d0
    static int32_t lGetAi_Religion(lua_State * L);
    // XP2 declaration 0x2cd29d0
    static int32_t lIsInitialized(lua_State * L);
    // XP2 declaration 0x2cd2a00
    static int32_t lIsHuman(lua_State * L);
    // XP2 declaration 0x2cd2a30
    static int32_t lIsBarbarian(lua_State * L);
    // XP2 declaration 0x2cd2a60
    static int32_t lIsTurnActive(lua_State * L);
    // XP2 declaration 0x2cd2a90
    static int32_t lIsTurnActiveComplete(lua_State * L);
    // XP2 declaration 0x2cd2ac0
    static int32_t lIsAlive(lua_State * L);
    // XP2 declaration 0x2cd2af0
    static int32_t lWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cd2b20
    static int32_t lIsMajor(lua_State * L);
    // XP2 declaration 0x2cd2b50
    static int32_t lGetScore(lua_State * L);
    // XP2 declaration 0x2cd2b80
    static int32_t lGetEra(lua_State * L);
    // XP2 declaration 0x2cd2bb0
    static int32_t lGrantYield(lua_State * L);
    // XP2 declaration 0x2cd2c10
    static int32_t lGrantWMDs(lua_State * L);
    // XP2 declaration 0x2cd2c60
    static int32_t lGetWMDs(lua_State * L);
    // XP2 declaration 0x2cd2c90
    static int32_t lGetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2cc0
    static int32_t lGetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2cf0
    static int32_t lGetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2d20
    static int32_t lChangeScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2d60
    static int32_t lChangeScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2da0
    static int32_t lChangeScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2de0
    static int32_t lSetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2e30
    static int32_t lSetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2e80
    static int32_t lSetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2ed0
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2cd2f00
    static int32_t lSetProperty(lua_State * L);
    // XP2 declaration 0x2cd2fd0
    static int32_t lAttachModifierByID(lua_State * L);
public:
    // XP2 declaration 0x2cd3110
    static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3190
    static const GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    // XP2 declaration 0x2cd3220
    static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
    // XP2 declaration 0x2cd3280
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd32b0
    IPlayer();
    // Linux XP2 RVA 0x2cd33b0
    static const char* GetTypeName() { return "Player"; }
};

} // namespace GameCore::Lua
