#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderPlayerManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager">> {
public:
    // XP2 declaration 0x2d42200
    static const char * GetTypeName();
    // XP2 declaration 0x2d46610
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d46a70
    // DWARF: static int32 lInitializePlayer(lua_State * L);
    static int32_t lInitializePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46ad0
    // DWARF: static int32 lUninitializePlayer(lua_State * L);
    static int32_t lUninitializePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46b20
    // DWARF: static int32 lIsPlayerInitialized(lua_State * L);
    static int32_t lIsPlayerInitialized(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46b80
    // DWARF: static int32 lSetPlayerLeader(lua_State * L);
    static int32_t lSetPlayerLeader(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46c50
    // DWARF: static int32 lSetPlayerSlotStatus(lua_State * L);
    static int32_t lSetPlayerSlotStatus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46cc0
    // DWARF: static int32 lSetPlayerStartingPosition(lua_State * L);
    static int32_t lSetPlayerStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46d40
    // DWARF: static int32 lSetLeaderStartingPosition(lua_State * L);
    static int32_t lSetLeaderStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46dc0
    // DWARF: static int32 lSetCivilizationStartingPosition(lua_State * L);
    static int32_t lSetCivilizationStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46e40
    // DWARF: static int32 lSetRandomMajorStartingPosition(lua_State * L);
    static int32_t lSetRandomMajorStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46eb0
    // DWARF: static int32 lSetRandomMinorStartingPosition(lua_State * L);
    static int32_t lSetRandomMinorStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46f20
    // DWARF: static int32 lClearPlayerStartingPosition(lua_State * L);
    static int32_t lClearPlayerStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46f70
    // DWARF: static int32 lClearStartingPosition(lua_State * L);
    static int32_t lClearStartingPosition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46fe0
    // DWARF: static int32 lSetPlayerEra(lua_State * L);
    static int32_t lSetPlayerEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47040
    // DWARF: static int32 lSetPlayerHasTech(lua_State * L);
    static int32_t lSetPlayerHasTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d470b0
    // DWARF: static int32 lSetPlayerHasCivic(lua_State * L);
    static int32_t lSetPlayerHasCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47120
    // DWARF: static int32 lSetPlayerGold(lua_State * L);
    static int32_t lSetPlayerGold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d471a0
    // DWARF: static int32 lSetPlayerFaith(lua_State * L);
    static int32_t lSetPlayerFaith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47220
    // DWARF: static int32 lAddPlayer(lua_State * L);
    static int32_t lAddPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47270
    // DWARF: static int32 lGetSlotStatus(lua_State * L);
    static int32_t lGetSlotStatus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d472f0
    // DWARF: static int32 lGetPlayerConfig(lua_State * L);
    static int32_t lGetPlayerConfig(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47740
    // DWARF: static int32 lGetMaxPlayers(lua_State * L);
    static int32_t lGetMaxPlayers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47760
    // DWARF: static int32 lPlayerHasTech(lua_State * L);
    static int32_t lPlayerHasTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47800
    // DWARF: static int32 lPlayerHasCivic(lua_State * L);
    static int32_t lPlayerHasCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d478a0
    // DWARF: static int32 lGetStartPositionInfo(lua_State * L);
    static int32_t lGetStartPositionInfo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d479f0
    // DWARF: static int32 lGetStartPositionPlayer(lua_State * L);
    static int32_t lGetStartPositionPlayer(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d47aa0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
