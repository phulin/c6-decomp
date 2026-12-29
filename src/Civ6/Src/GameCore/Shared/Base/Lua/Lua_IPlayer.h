#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua { class PlayerReference; }
namespace GameCore::Player { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayer : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x2cd1aa0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd1d00
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd1cf0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd33b0
    static const char * GetTypeName();
    // XP2 declaration 0x2cd3110
    static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3280
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3190
    static const GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    // XP2 declaration 0x2cd3220
    static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
protected:
    // XP2 declaration 0x2cd1b20
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cd29d0
    static int32 lIsInitialized(lua_State * L);
    // XP2 declaration 0x2cd2a00
    static int32 lIsHuman(lua_State * L);
    // XP2 declaration 0x2cd2a30
    static int32 lIsBarbarian(lua_State * L);
    // XP2 declaration 0x2cd2a60
    static int32 lIsTurnActive(lua_State * L);
    // XP2 declaration 0x2cd2a90
    static int32 lIsTurnActiveComplete(lua_State * L);
    // XP2 declaration 0x2cd2ac0
    static int32 lIsAlive(lua_State * L);
    // XP2 declaration 0x2cd2af0
    static int32 lWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cd2b20
    static int32 lIsMajor(lua_State * L);
    // XP2 declaration 0x2cd2b50
    static int32 lGetScore(lua_State * L);
    // XP2 declaration 0x2cd2b80
    static int32 lGetEra(lua_State * L);
    // XP2 declaration 0x2cd2530
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2cd2560
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cd25a0
    static int32 lGetTeam(lua_State * L);
    // XP2 declaration 0x2cd25d0
    static int32 lGetCities(lua_State * L);
    // XP2 declaration 0x2cd2600
    static int32 lGetDistricts(lua_State * L);
    // XP2 declaration 0x2cd2630
    static int32 lGetUnits(lua_State * L);
    // XP2 declaration 0x2cd2660
    static int32 lGetTechs(lua_State * L);
    // XP2 declaration 0x2cd2690
    static int32 lGetTrade(lua_State * L);
    // XP2 declaration 0x2cd26f0
    static int32 lGetTreasury(lua_State * L);
    // XP2 declaration 0x2cd2750
    static int32 lGetDiplomacy(lua_State * L);
    // XP2 declaration 0x2cd2720
    static int32 lGetCulture(lua_State * L);
    // XP2 declaration 0x2cd2780
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2cd27b0
    static int32 lGetResources(lua_State * L);
    // XP2 declaration 0x2cd26c0
    static int32 lGetStats(lua_State * L);
    // XP2 declaration 0x2cd27e0
    static int32 lGetGreatPeoplePoints(lua_State * L);
    // XP2 declaration 0x2cd2810
    static int32 lGetInfluence(lua_State * L);
    // XP2 declaration 0x2cd2840
    static int32 lGetEras(lua_State * L);
    // XP2 declaration 0x2cd2bb0
    static int32 lGrantYield(lua_State * L);
    // XP2 declaration 0x2cd2c10
    static int32 lGrantWMDs(lua_State * L);
    // XP2 declaration 0x2cd2c60
    static int32 lGetWMDs(lua_State * L);
    // XP2 declaration 0x2cd2870
    static int32 lGetAi_Diplomacy(lua_State * L);
    // XP2 declaration 0x2cd28a0
    static int32 lGetAi_Military(lua_State * L);
    // XP2 declaration 0x2cd28d0
    static int32 lGetAi_Religion(lua_State * L);
    // XP2 declaration 0x2cd2900
    static int32 lGetStartingPlot(lua_State * L);
    // XP2 declaration 0x2cd2960
    static int32 lSetStartingPlot(lua_State * L);
    // XP2 declaration 0x2cd2c90
    static int32 lGetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2cc0
    static int32 lGetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2cf0
    static int32 lGetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2d20
    static int32 lChangeScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2d60
    static int32 lChangeScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2da0
    static int32 lChangeScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2de0
    static int32 lSetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2e30
    static int32 lSetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2e80
    static int32 lSetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2ed0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cd2f00
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2cd2fd0
    static int32 lAttachModifierByID(lua_State * L);
    // XP2 declaration 0x2cd3130
    static GameCore::Player::Instance * GetPlayerInstance(lua_State * L);
};

inline const char * IPlayer::GetTypeName() { return "Player"; }
}
