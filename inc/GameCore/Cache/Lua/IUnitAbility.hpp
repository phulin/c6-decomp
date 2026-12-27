#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Unit { class Ability; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitAbility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
public:
    // XP2 declaration 0x27af740
    static void Register(lua_State * L);
    // XP2 declaration 0x27af7c0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27af7b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27af800
    static int32 lGetAbilities(lua_State * L);
};

} // namespace GameCore::Cache::Lua
