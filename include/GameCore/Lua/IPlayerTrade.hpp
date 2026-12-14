#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
public:
    // Linux XP2 RVA 0x2cd6230
    static const char* GetTypeName() { return "PlayerTrade"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cdd960
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
    IPlayerTrade();
protected:
    static int32_t lCountOutgoingRoutes(lua_State * L);
    static int32_t lGetOutgoingRouteCapacity(lua_State * L);
};

} // namespace GameCore::Lua
