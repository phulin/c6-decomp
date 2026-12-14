#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">> {
public:
    // XP2 declaration 0x2cb2720
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2790
    // DWARF: static GameCore::Game::Instance * GetInstance(lua_State *, int);
    static GameCore::Game::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cb27a0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb2b20
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2b60
    // DWARF: static int32 lGetTradeManager(lua_State * L);
    static int32_t lGetTradeManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2b90
    // DWARF: static int32 lGetGreatPeople(lua_State * L);
    static int32_t lGetGreatPeople(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2bc0
    // DWARF: static int32 lGetQuestsManager(lua_State * L);
    static int32_t lGetQuestsManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2bf0
    // DWARF: static int32 lGetBarbarianManager(lua_State * L);
    static int32_t lGetBarbarianManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2c20
    // DWARF: static int32 lGetFalloutManager(lua_State * L);
    static int32_t lGetFalloutManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2c50
    // DWARF: static int32 lGetHeroesManager(lua_State * L);
    static int32_t lGetHeroesManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2c80
    // DWARF: static int32 lGetRandNum(lua_State * L);
    static int32_t lGetRandNum(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2ce0
    // DWARF: static int32 lGetPhaseName(lua_State * L);
    static int32_t lGetPhaseName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2d10
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2d40
    // DWARF: static int32 lGetGameDiplomacy(lua_State * L);
    static int32_t lGetGameDiplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2d70
    // DWARF: static int32 lRetirePlayer(lua_State * L);
    static int32_t lRetirePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2dc0
    // DWARF: static int32 lIsVictoryEnabled(lua_State * L);
    static int32_t lIsVictoryEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2e50
    // DWARF: static int32 lIsDefeatEnabled(lua_State * L);
    static int32_t lIsDefeatEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2ee0
    // DWARF: static int32 lGetDefeatRequirements(lua_State * L);
    static int32_t lGetDefeatRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2fc0
    // DWARF: static int32 lGetVictoryRequirements(lua_State * L);
    static int32_t lGetVictoryRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb30a0
    // DWARF: static int32 lGetWinningTeam(lua_State * L);
    static int32_t lGetWinningTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3120
    // DWARF: static int32 lGetVictoryProgressForTeam(lua_State * L);
    static int32_t lGetVictoryProgressForTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3210
    // DWARF: static int32 lSetWinningTeam(lua_State * L);
    static int32_t lSetWinningTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3270
    // DWARF: static int32 lGetPlayers(lua_State * L);
    static int32_t lGetPlayers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb35c0
    // DWARF: static int32 lWriteHistoryLog(lua_State * L);
    static int32_t lWriteHistoryLog(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb35d0
    // DWARF: static int32 lAddWorldViewText(lua_State * L);
    static int32_t lAddWorldViewText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3a90
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3ae0
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3b60
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3ba0
    // DWARF: static int32 lGetObjectFromComponentID(lua_State * L);
    static int32_t lGetObjectFromComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3bf0
    // DWARF: static int32 lUnlockAchievement(lua_State * L);
    static int32_t lUnlockAchievement(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb3c60
    IGame();
protected:
    // XP2 declaration 0x2cb3cc0
    // DWARF: static int32 lGetCurrentGameTurn(lua_State * L);
    static int32_t lGetCurrentGameTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3cd0
    // DWARF: static int32 lSetCurrentGameTurn(lua_State * L);
    static int32_t lSetCurrentGameTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3ce0
    // DWARF: static int32 lGetLocalPlayer(lua_State * L);
    static int32_t lGetLocalPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3cf0
    // DWARF: static int32 lGetLocalObserver(lua_State * L);
    static int32_t lGetLocalObserver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d00
    // DWARF: static int32 lObserverCanSeePlayer(lua_State * L);
    static int32_t lObserverCanSeePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d10
    // DWARF: static int32 lGetRandomSeed(lua_State * L);
    static int32_t lGetRandomSeed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d20
    // DWARF: static int32 lSetRandomSeed(lua_State * L);
    static int32_t lSetRandomSeed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d30
    // DWARF: static int32 lIsAllowStrategicCommands(lua_State * L);
    static int32_t lIsAllowStrategicCommands(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d40
    // DWARF: static int32 lIsAllowTacticalCommands(lua_State * L);
    static int32_t lIsAllowTacticalCommands(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d50
    // DWARF: static int32 lGetCurrentTurnPhase(lua_State * L);
    static int32_t lGetCurrentTurnPhase(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d60
    // DWARF: static int32 lGetCurrentTurnPhaseName(lua_State * L);
    static int32_t lGetCurrentTurnPhaseName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d70
    // DWARF: static int32 lGetCurrentTurnSegment(lua_State * L);
    static int32_t lGetCurrentTurnSegment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb3d80
    // DWARF: static int32 lGetCurrentTurnSegmentName(lua_State * L);
    static int32_t lGetCurrentTurnSegmentName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb5590
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
