#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Player { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderPlayerManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager> {
public:
    // XP2 declaration 0x2d46610
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d47aa0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d42200
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d46a70
    static int32 lInitializePlayer(lua_State * L);
    // XP2 declaration 0x2d46ad0
    static int32 lUninitializePlayer(lua_State * L);
    // XP2 declaration 0x2d46b20
    static int32 lIsPlayerInitialized(lua_State * L);
    // XP2 declaration 0x2d46b80
    static int32 lSetPlayerLeader(lua_State * L);
    // XP2 declaration 0x2d46c50
    static int32 lSetPlayerSlotStatus(lua_State * L);
    // XP2 declaration 0x2d46cc0
    static int32 lSetPlayerStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46d40
    static int32 lSetLeaderStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46dc0
    static int32 lSetCivilizationStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46e40
    static int32 lSetRandomMajorStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46eb0
    static int32 lSetRandomMinorStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46f20
    static int32 lClearPlayerStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46f70
    static int32 lClearStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46fe0
    static int32 lSetPlayerEra(lua_State * L);
    // XP2 declaration 0x2d47040
    static int32 lSetPlayerHasTech(lua_State * L);
    // XP2 declaration 0x2d470b0
    static int32 lSetPlayerHasCivic(lua_State * L);
    // XP2 declaration 0x2d47120
    static int32 lSetPlayerGold(lua_State * L);
    // XP2 declaration 0x2d471a0
    static int32 lSetPlayerFaith(lua_State * L);
    // XP2 declaration 0x2d47220
    static int32 lAddPlayer(lua_State * L);
    // XP2 declaration 0x2d47270
    static int32 lGetSlotStatus(lua_State * L);
    // XP2 declaration 0x2d472f0
    static int32 lGetPlayerConfig(lua_State * L);
    // XP2 declaration 0x2d47740
    static int32 lGetMaxPlayers(lua_State * L);
    // XP2 declaration 0x2d47760
    static int32 lPlayerHasTech(lua_State * L);
    // XP2 declaration 0x2d47800
    static int32 lPlayerHasCivic(lua_State * L);
    // XP2 declaration 0x2d478a0
    static int32 lGetStartPositionInfo(lua_State * L);
    // XP2 declaration 0x2d479f0
    static int32 lGetStartPositionPlayer(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderPlayerManager::GetTypeName() { return "WorldBuilderPlayerManager"; }
}
