#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"
#include "Lua/Table.hpp"

namespace GameCore::Cache::Lua {

class IGameCulture : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture> {
public:
    // Linux XP2 RVA 0x278b360
    static const char* GetTypeName() { return "CacheGameCulture"; }
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278b3b0
    static int32_t lGetActiveCivicNodes(lua_State * L);
public:
    // Linux XP2 RVA 0x278b500
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
private:
    // XP2 declaration 0x278b510
    // DWARF: static Lua::Table ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode);
    static ::Lua::Table ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode);
};

} // namespace GameCore::Cache::Lua
