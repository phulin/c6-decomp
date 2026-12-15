#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> {
public:
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerGovernors();
protected:
    // XP2 declaration 0x2cd9ed0
    static int32_t lGetGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ee0
    static int32_t lChangeGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ef0
    static int32_t lGetGovernorPointsSpent(lua_State * L);
public:
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
