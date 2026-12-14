#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> {
public:
    // Linux XP2 RVA 0x279e9a0
    static const char* GetTypeName() { return "CachePlayerGreatPeoplePoints"; }
    // XP2 declaration 0x27a4bc0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a4c30
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a4c40
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a4cb0
    IPlayerGreatPeoplePoints();
protected:
    // XP2 declaration 0x27a4cd0
    static int32_t lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x27a4ce0
    static int32_t lGetPointsPerTurn(lua_State * L);
};

} // namespace GameCore::Cache::Lua
