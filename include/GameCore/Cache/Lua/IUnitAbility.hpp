#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitAbility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
public:
    // Linux XP2 RVA 0x27af6b0
    static const char* GetTypeName() { return "CacheUnitAbility"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27af7b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27af800
    static int32_t lGetAbilities(lua_State * L);
public:
    IUnitAbility();
};

} // namespace GameCore::Cache::Lua
