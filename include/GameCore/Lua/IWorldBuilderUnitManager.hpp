#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderUnitManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d47e70
    static int32_t lCreate(lua_State * L);
    // XP2 declaration 0x2d47f60
    static int32_t lRemove(lua_State * L);
    // XP2 declaration 0x2d47fd0
    static int32_t lRemoveAt(lua_State * L);
    // XP2 declaration 0x2d480f0
    static int32_t lRemoveAll(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
};

} // namespace GameCore::Lua
