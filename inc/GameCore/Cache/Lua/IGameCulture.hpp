#pragma once

#include "Libraries.hpp"

namespace Lua { class Table; }
struct lua_State;

#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IGameCulture : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture> {
public:
    // XP2 declaration 0x278b370
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278b500
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b360
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278b3b0
    static int32 lGetActiveCivicNodes(lua_State * L);
private:
    // XP2 declaration 0x278b510
    static ::Lua::Table ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode);
};

} // namespace GameCore::Cache::Lua
