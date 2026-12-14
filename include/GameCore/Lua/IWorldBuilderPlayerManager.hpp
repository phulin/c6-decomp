#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderPlayerManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager> {
public:
    // Linux XP2 RVA 0x2d42200
    static const char* GetTypeName() { return "WorldBuilderPlayerManager"; }
    // XP2 declaration 0x2d46610
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d46a70
    static int32_t lInitializePlayer(lua_State * L);
    // XP2 declaration 0x2d46ad0
    static int32_t lUninitializePlayer(lua_State * L);
    // XP2 declaration 0x2d46b20
    static int32_t lIsPlayerInitialized(lua_State * L);
    // XP2 declaration 0x2d46b80
    static int32_t lSetPlayerLeader(lua_State * L);
    // XP2 declaration 0x2d46c50
    static int32_t lSetPlayerSlotStatus(lua_State * L);
    // XP2 declaration 0x2d46cc0
    static int32_t lSetPlayerStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46d40
    static int32_t lSetLeaderStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46dc0
    static int32_t lSetCivilizationStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46e40
    static int32_t lSetRandomMajorStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46eb0
    static int32_t lSetRandomMinorStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46f20
    static int32_t lClearPlayerStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46f70
    static int32_t lClearStartingPosition(lua_State * L);
    // XP2 declaration 0x2d46fe0
    static int32_t lSetPlayerEra(lua_State * L);
    // XP2 declaration 0x2d47040
    static int32_t lSetPlayerHasTech(lua_State * L);
    // XP2 declaration 0x2d470b0
    static int32_t lSetPlayerHasCivic(lua_State * L);
    // XP2 declaration 0x2d47120
    static int32_t lSetPlayerGold(lua_State * L);
    // XP2 declaration 0x2d471a0
    static int32_t lSetPlayerFaith(lua_State * L);
    // XP2 declaration 0x2d47220
    static int32_t lAddPlayer(lua_State * L);
    // XP2 declaration 0x2d47270
    static int32_t lGetSlotStatus(lua_State * L);
    // XP2 declaration 0x2d472f0
    static int32_t lGetPlayerConfig(lua_State * L);
    // XP2 declaration 0x2d47740
    static int32_t lGetMaxPlayers(lua_State * L);
    // XP2 declaration 0x2d47760
    static int32_t lPlayerHasTech(lua_State * L);
    // XP2 declaration 0x2d47800
    static int32_t lPlayerHasCivic(lua_State * L);
    // XP2 declaration 0x2d478a0
    static int32_t lGetStartPositionInfo(lua_State * L);
    // XP2 declaration 0x2d479f0
    static int32_t lGetStartPositionPlayer(lua_State * L);
public:
    // Linux XP2 RVA 0x2d47aa0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
