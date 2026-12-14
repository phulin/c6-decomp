#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitAbility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
public:
    // Linux XP2 RVA 0x27af6b0
    static const char* GetTypeName() { return "CacheUnitAbility"; }
    // XP2 declaration 0x27af740
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27af7b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27af7c0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27af800
    static int32_t lGetAbilities(lua_State * L);
public:
    // XP2 declaration 0x27af8e0
    IUnitAbility();
};

} // namespace GameCore::Cache::Lua
