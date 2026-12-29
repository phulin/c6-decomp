#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Game { class Instance; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance> {
public:
    // XP2 declaration 0x2786af0
    static void Register(lua_State * L);
    // XP2 declaration 0x278b1d0
    static const char * GetInstanceName();
    // XP2 declaration 0x2786b60
    static GameCore::Cache::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2786b70
    virtual void RegisterMembers(lua_State * L);
    // XP2 declaration 0x2786ad0
    static GameCore::IntRange GetRandNum(GameCore::IntRange iNum, const char * pszLog);
protected:
    // XP2 declaration 0x2788750
    static int32 lGetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2788760
    static int32 lGetMaxGameTurns(lua_State * L);
    // XP2 declaration 0x2788770
    static int32 lGetGameEndTurn(lua_State * L);
    // XP2 declaration 0x2788780
    static int32 lGetLocalPlayer(lua_State * L);
    // XP2 declaration 0x2788790
    static int32 lGetLocalObserver(lua_State * L);
    // XP2 declaration 0x27887a0
    static int32 lObserverCanSeePlayer(lua_State * L);
    // XP2 declaration 0x2786fd0
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2787010
    static int32 lGetTradeManager(lua_State * L);
    // XP2 declaration 0x2787040
    static int32 lGetGreatPeople(lua_State * L);
    // XP2 declaration 0x2787070
    static int32 lGetQuestsManager(lua_State * L);
    // XP2 declaration 0x27870a0
    static int32 lGetGossipManager(lua_State * L);
    // XP2 declaration 0x27870d0
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2787130
    static int32 lGetFalloutManager(lua_State * L);
    // XP2 declaration 0x27884c0
    static int32 lGetHeroesManager(lua_State * L);
    // XP2 declaration 0x27884f0
    static int32 lGetEconomicManager(lua_State * L);
    // XP2 declaration 0x2787160
    static int32 lGetNationalParks(lua_State * L);
    // XP2 declaration 0x2787100
    static int32 lGetGameDiplomacy(lua_State * L);
    // XP2 declaration 0x2788520
    static int32 lGetBarbarianManager(lua_State * L);
    // XP2 declaration 0x27887c0
    static int32 lIsAllowTacticalCommands(lua_State * L);
    // XP2 declaration 0x27887b0
    static int32 lIsAllowStrategicCommands(lua_State * L);
    // XP2 declaration 0x27887d0
    static int32 lGetCurrentTurnPhase(lua_State * L);
    // XP2 declaration 0x27887e0
    static int32 lGetCurrentTurnPhaseName(lua_State * L);
    // XP2 declaration 0x27887f0
    static int32 lGetCurrentTurnPhaseSound(lua_State * L);
    // XP2 declaration 0x2788800
    static int32 lGetCurrentTurnSegment(lua_State * L);
    // XP2 declaration 0x2788810
    static int32 lGetCurrentTurnSegmentName(lua_State * L);
    // XP2 declaration 0x2787190
    static int32 lGetPhaseName(lua_State * L);
    // XP2 declaration 0x27871c0
    static int32 lGetPhaseSound(lua_State * L);
    // XP2 declaration 0x27871f0
    static int32 lGetPlayers(lua_State * L);
    // XP2 declaration 0x2787540
    static int32 lGetUnits(lua_State * L);
    // XP2 declaration 0x2787870
    static int32 lGetActivePlayerCount(lua_State * L);
    // XP2 declaration 0x2787890
    static int32 lGetGreatWorkType(lua_State * L);
    // XP2 declaration 0x2787900
    static int32 lGetGreatWorkPlayer(lua_State * L);
    // XP2 declaration 0x2787970
    static int32 lGetArtifactAtPlot(lua_State * L);
    // XP2 declaration 0x27879b0
    static int32 lGetArtifactByIndex(lua_State * L);
    // XP2 declaration 0x27879d0
    static int32 lIsVictoryEnabled(lua_State * L);
    // XP2 declaration 0x2787a60
    static int32 lIsDefeatEnabled(lua_State * L);
    // XP2 declaration 0x2787af0
    static int32 lGetDefeatRequirements(lua_State * L);
    // XP2 declaration 0x2787bd0
    static int32 lGetVictoryRequirements(lua_State * L);
    // XP2 declaration 0x2787cb0
    static int32 lGetVictoryProgressForTeam(lua_State * L);
    static int32 lGetWinningPlayer(lua_State *);
    // XP2 declaration 0x2787da0
    static int32 lGetWinningTeam(lua_State * L);
    // XP2 declaration 0x2788820
    static int32 lGetGreatWorkTypeFromIndex(lua_State * L);
    // XP2 declaration 0x2787e20
    static int32 lGetGreatWorkDataFromIndex(lua_State * L);
    // XP2 declaration 0x2788070
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2788140
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x2788180
    static int32 lGetUnitNamePrefix(lua_State * L);
    // XP2 declaration 0x2788230
    static int32 lGetUnitNameSuffix(lua_State * L);
    // XP2 declaration 0x27882e0
    static int32 lGenerateUnitName(lua_State * L);
    // XP2 declaration 0x2788460
    static int32 lGetTechs(lua_State * L);
    // XP2 declaration 0x2788490
    static int32 lGetCulture(lua_State * L);
private:
    // XP2 declaration 0x2788550
    static const GameCore::Cache::City::Instance * GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation);
};

inline const char * IGame::GetInstanceName() { return "Game"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentGameTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentGameTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhase(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhase);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhaseName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnSegmentName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegmentName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhaseSound(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnSegment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegment);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetGameEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGameEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetGreatWorkTypeFromIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGreatWorkTypeFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetLocalObserver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalObserver);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetLocalPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetMaxGameTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetMaxGameTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lIsAllowStrategicCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowStrategicCommands);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lIsAllowTacticalCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowTacticalCommands);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lObserverCanSeePlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::ObserverCanSeePlayer);
}
}
