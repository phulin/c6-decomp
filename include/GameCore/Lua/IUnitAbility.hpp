#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitAbility : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lCanHaveAbility(lua_State * L);
    static int32_t lGetAbilities(lua_State * L);
    static int32_t lAddAbilityCount(lua_State * L);
    static int32_t lRemoveAbilityCount(lua_State * L);
    static int32_t lChangeAbilityCount(lua_State * L);
    static int32_t lHasAbility(lua_State * L);
    static int32_t lGetAbilityCount(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
};

} // namespace GameCore::Lua
