#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance> {
public:
    static void Register(lua_State * L);
    static Simulation::Initialization::Initializer* GetInstance(lua_State *, int);
    virtual void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetComponentID(lua_State * L);
    static int32_t lGetTradeManager(lua_State * L);
    static int32_t lGetGreatPeople(lua_State * L);
    static int32_t lGetQuestsManager(lua_State * L);
    static int32_t lGetBarbarianManager(lua_State * L);
    static int32_t lGetFalloutManager(lua_State * L);
    static int32_t lGetHeroesManager(lua_State * L);
    static int32_t lGetRandNum(lua_State * L);
    static int32_t lGetPhaseName(lua_State * L);
    static int32_t lGetReligion(lua_State * L);
    static int32_t lGetGameDiplomacy(lua_State * L);
    static int32_t lRetirePlayer(lua_State * L);
    static int32_t lIsVictoryEnabled(lua_State * L);
    static int32_t lIsDefeatEnabled(lua_State * L);
    static int32_t lGetDefeatRequirements(lua_State * L);
    static int32_t lGetVictoryRequirements(lua_State * L);
    static int32_t lGetWinningTeam(lua_State * L);
    static int32_t lGetVictoryProgressForTeam(lua_State * L);
    static int32_t lSetWinningTeam(lua_State * L);
    static int32_t lGetPlayers(lua_State * L);
    // XP2 declaration 0x2cb35c0
    static int32_t lWriteHistoryLog(lua_State * L);
    // XP2 declaration 0x2cb35d0
    static int32_t lAddWorldViewText(lua_State * L);
    static int32_t lGetProperty(lua_State * L);
    static int32_t lSetProperty(lua_State * L);
    static int32_t lGetProperties(lua_State * L);
    static int32_t lGetObjectFromComponentID(lua_State * L);
    // XP2 declaration 0x2cb3bf0
    static int32_t lUnlockAchievement(lua_State * L);
public:
    IGame();
protected:
    static int32_t lGetCurrentGameTurn(lua_State * L);
    static int32_t lSetCurrentGameTurn(lua_State * L);
    static int32_t lGetLocalPlayer(lua_State * L);
    static int32_t lGetLocalObserver(lua_State * L);
    static int32_t lObserverCanSeePlayer(lua_State * L);
    static int32_t lGetRandomSeed(lua_State * L);
    static int32_t lSetRandomSeed(lua_State * L);
    static int32_t lIsAllowStrategicCommands(lua_State * L);
    static int32_t lIsAllowTacticalCommands(lua_State * L);
    static int32_t lGetCurrentTurnPhase(lua_State * L);
    static int32_t lGetCurrentTurnPhaseName(lua_State * L);
    static int32_t lGetCurrentTurnSegment(lua_State * L);
    static int32_t lGetCurrentTurnSegmentName(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb5590
    static const char* GetInstanceName() { return "Game"; }
};

} // namespace GameCore::Lua
