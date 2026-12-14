#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance> {
public:
    // XP2 declaration 0x2cb2720
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb2790
    static GameCore::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cb27a0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb2b20
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cb2b60
    static int32_t lGetTradeManager(lua_State * L);
    // XP2 declaration 0x2cb2b90
    static int32_t lGetGreatPeople(lua_State * L);
    // XP2 declaration 0x2cb2bc0
    static int32_t lGetQuestsManager(lua_State * L);
    // XP2 declaration 0x2cb2bf0
    static int32_t lGetBarbarianManager(lua_State * L);
    // XP2 declaration 0x2cb2c20
    static int32_t lGetFalloutManager(lua_State * L);
    // XP2 declaration 0x2cb2c50
    static int32_t lGetHeroesManager(lua_State * L);
    // XP2 declaration 0x2cb2c80
    static int32_t lGetRandNum(lua_State * L);
    // XP2 declaration 0x2cb2ce0
    static int32_t lGetPhaseName(lua_State * L);
    // XP2 declaration 0x2cb2d10
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2cb2d40
    static int32_t lGetGameDiplomacy(lua_State * L);
    // XP2 declaration 0x2cb2d70
    static int32_t lRetirePlayer(lua_State * L);
    // XP2 declaration 0x2cb2dc0
    static int32_t lIsVictoryEnabled(lua_State * L);
    // XP2 declaration 0x2cb2e50
    static int32_t lIsDefeatEnabled(lua_State * L);
    // XP2 declaration 0x2cb2ee0
    static int32_t lGetDefeatRequirements(lua_State * L);
    // XP2 declaration 0x2cb2fc0
    static int32_t lGetVictoryRequirements(lua_State * L);
    // XP2 declaration 0x2cb30a0
    static int32_t lGetWinningTeam(lua_State * L);
    // XP2 declaration 0x2cb3120
    static int32_t lGetVictoryProgressForTeam(lua_State * L);
    // XP2 declaration 0x2cb3210
    static int32_t lSetWinningTeam(lua_State * L);
    // XP2 declaration 0x2cb3270
    static int32_t lGetPlayers(lua_State * L);
    // XP2 declaration 0x2cb35c0
    static int32_t lWriteHistoryLog(lua_State * L);
    // XP2 declaration 0x2cb35d0
    static int32_t lAddWorldViewText(lua_State * L);
    // XP2 declaration 0x2cb3a90
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2cb3ae0
    static int32_t lSetProperty(lua_State * L);
    // XP2 declaration 0x2cb3b60
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x2cb3ba0
    static int32_t lGetObjectFromComponentID(lua_State * L);
    // XP2 declaration 0x2cb3bf0
    static int32_t lUnlockAchievement(lua_State * L);
public:
    // XP2 declaration 0x2cb3c60
    IGame();
protected:
    // XP2 declaration 0x2cb3cc0
    static int32_t lGetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2cb3cd0
    static int32_t lSetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2cb3ce0
    static int32_t lGetLocalPlayer(lua_State * L);
    // XP2 declaration 0x2cb3cf0
    static int32_t lGetLocalObserver(lua_State * L);
    // XP2 declaration 0x2cb3d00
    static int32_t lObserverCanSeePlayer(lua_State * L);
    // XP2 declaration 0x2cb3d10
    static int32_t lGetRandomSeed(lua_State * L);
    // XP2 declaration 0x2cb3d20
    static int32_t lSetRandomSeed(lua_State * L);
    // XP2 declaration 0x2cb3d30
    static int32_t lIsAllowStrategicCommands(lua_State * L);
    // XP2 declaration 0x2cb3d40
    static int32_t lIsAllowTacticalCommands(lua_State * L);
    // XP2 declaration 0x2cb3d50
    static int32_t lGetCurrentTurnPhase(lua_State * L);
    // XP2 declaration 0x2cb3d60
    static int32_t lGetCurrentTurnPhaseName(lua_State * L);
    // XP2 declaration 0x2cb3d70
    static int32_t lGetCurrentTurnSegment(lua_State * L);
    // XP2 declaration 0x2cb3d80
    static int32_t lGetCurrentTurnSegmentName(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb5590
    static const char* GetInstanceName() { return "Game"; }
};

} // namespace GameCore::Lua
