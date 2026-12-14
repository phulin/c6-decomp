#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameCulture : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture">> {
public:
    // XP2 declaration 0x278b360
    static const char * GetTypeName();
    // XP2 declaration 0x278b370
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278b3b0
    // DWARF: static int32 lGetActiveCivicNodes(lua_State * L);
    static int32_t lGetActiveCivicNodes(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278b500
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x278b510
    // DWARF: static Lua::Table ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode);
    static xp2::Type<"Lua::Table"> ExposeCivicNode(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::Cache::Game::Culture::CivicNode"> & kCivicNode);
};

} // namespace xp2::GameCore::Cache::Lua
