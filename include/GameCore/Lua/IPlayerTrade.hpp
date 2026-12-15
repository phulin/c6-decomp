#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerTrade();
protected:
    static int32_t lCountOutgoingRoutes(lua_State * L);
    static int32_t lGetOutgoingRouteCapacity(lua_State * L);
};

} // namespace GameCore::Lua
