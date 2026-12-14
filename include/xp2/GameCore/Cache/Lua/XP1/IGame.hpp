#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IGame.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IGame : public GameCore::Cache::Lua::IGame {
public:
    // XP2 declaration 0x280def0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280df60
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x280dfb0
    // DWARF: static int32 lGetHistoryManager(lua_State * L);
    static int32_t lGetHistoryManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280dff0
    // DWARF: static int32 lGetEras(lua_State * L);
    static int32_t lGetEras(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280e030
    // DWARF: static int32 lGetEmergencyManager(lua_State * L);
    static int32_t lGetEmergencyManager(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280e070
    IGame();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
