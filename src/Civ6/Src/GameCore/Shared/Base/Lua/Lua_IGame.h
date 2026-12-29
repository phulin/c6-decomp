#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Lua {

enum class WorldTextParameters : uint { MessageType = 835787561, MessageText = static_cast<uint>(-2038109241), PlotX = 492201659, PlotY = 1783715373, TargetID = 75639572, Visibility = static_cast<uint>(-517161169), Delay = static_cast<uint>(-1935388576), };

} // namespace GameCore::Lua

namespace GameCore::Game { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance> {
public:
    // XP2 declaration 0x2cb2720
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb5590
    static const char * GetInstanceName();
    // XP2 declaration 0x2cb2790
    static GameCore::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cb27a0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb3cc0
    static int32 lGetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2cb3cd0
    static int32 lSetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2cb3ce0
    static int32 lGetLocalPlayer(lua_State * L);
    // XP2 declaration 0x2cb3cf0
    static int32 lGetLocalObserver(lua_State * L);
    // XP2 declaration 0x2cb3d00
    static int32 lObserverCanSeePlayer(lua_State * L);
    // XP2 declaration 0x2cb2b20
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cb2b60
    static int32 lGetTradeManager(lua_State * L);
    // XP2 declaration 0x2cb2b90
    static int32 lGetGreatPeople(lua_State * L);
    // XP2 declaration 0x2cb2bc0
    static int32 lGetQuestsManager(lua_State * L);
    // XP2 declaration 0x2cb2d10
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2cb2bf0
    static int32 lGetBarbarianManager(lua_State * L);
    // XP2 declaration 0x2cb2c20
    static int32 lGetFalloutManager(lua_State * L);
    // XP2 declaration 0x2cb2c50
    static int32 lGetHeroesManager(lua_State * L);
    // XP2 declaration 0x2cb3d10
    static int32 lGetRandomSeed(lua_State * L);
    // XP2 declaration 0x2cb3d20
    static int32 lSetRandomSeed(lua_State * L);
    // XP2 declaration 0x2cb2c80
    static int32 lGetRandNum(lua_State * L);
    // XP2 declaration 0x2cb3d30
    static int32 lIsAllowStrategicCommands(lua_State * L);
    // XP2 declaration 0x2cb3d40
    static int32 lIsAllowTacticalCommands(lua_State * L);
    // XP2 declaration 0x2cb2ce0
    static int32 lGetPhaseName(lua_State * L);
    // XP2 declaration 0x2cb3d50
    static int32 lGetCurrentTurnPhase(lua_State * L);
    // XP2 declaration 0x2cb3d60
    static int32 lGetCurrentTurnPhaseName(lua_State * L);
    // XP2 declaration 0x2cb3d70
    static int32 lGetCurrentTurnSegment(lua_State * L);
    // XP2 declaration 0x2cb3d80
    static int32 lGetCurrentTurnSegmentName(lua_State * L);
    // XP2 declaration 0x2cb2d40
    static int32 lGetGameDiplomacy(lua_State * L);
    // XP2 declaration 0x2cb2d70
    static int32 lRetirePlayer(lua_State * L);
    // XP2 declaration 0x2cb2dc0
    static int32 lIsVictoryEnabled(lua_State * L);
    // XP2 declaration 0x2cb2e50
    static int32 lIsDefeatEnabled(lua_State * L);
    // XP2 declaration 0x2cb2ee0
    static int32 lGetDefeatRequirements(lua_State * L);
    // XP2 declaration 0x2cb2fc0
    static int32 lGetVictoryRequirements(lua_State * L);
    // XP2 declaration 0x2cb30a0
    static int32 lGetWinningTeam(lua_State * L);
    // XP2 declaration 0x2cb3120
    static int32 lGetVictoryProgressForTeam(lua_State * L);
    // XP2 declaration 0x2cb3210
    static int32 lSetWinningTeam(lua_State * L);
    // XP2 declaration 0x2cb3270
    static int32 lGetPlayers(lua_State * L);
    // XP2 declaration 0x2cb35c0
    static int32 lWriteHistoryLog(lua_State * L);
    // XP2 declaration 0x2cb35d0
    static int32 lAddWorldViewText(lua_State * L);
    // XP2 declaration 0x2cb3a90
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cb3ae0
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2cb3b60
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x2cb3ba0
    static int32 lGetObjectFromComponentID(lua_State * L);
    // XP2 declaration 0x2cb3bf0
    static int32 lUnlockAchievement(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline int32 IGame::lGetHeroesManager(lua_State* L) {
    if (!GetInstance(L, 1)) return 0;
    IGameHeroesManager::Push(L, &Game::HeroesManager::Edit());
    return 1;
}
}
namespace GameCore::Lua {
inline const char * IGame::GetInstanceName() { return "Game"; }
}
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentGameTurn(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentGameTurn);
}
}
namespace GameCore::Lua {
inline int32 IGame::lSetCurrentGameTurn(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::SetCurrentGameTurn);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetLocalPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetLocalPlayer);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetLocalObserver(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetLocalObserver);
}
}
namespace GameCore::Lua {
inline int32 IGame::lObserverCanSeePlayer(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::ObserverCanSeePlayer);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetRandomSeed(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetRandomSeed);
}
}
namespace GameCore::Lua {
inline int32 IGame::lSetRandomSeed(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::SetRandomSeed);
}
}
namespace GameCore::Lua {
inline int32 IGame::lIsAllowStrategicCommands(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::IsAllowStrategicCommands);
}
}
namespace GameCore::Lua {
inline int32 IGame::lIsAllowTacticalCommands(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::IsAllowTacticalCommands);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnPhase(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnPhase);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnPhaseName(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnPhaseName);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnSegment(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnSegment);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnSegmentName(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnSegmentName);
}
}
