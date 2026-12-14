#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
public:
    // Linux XP2 RVA 0x2cd6230
    static const char* GetTypeName() { return "PlayerTrade"; }
    // XP2 declaration 0x2cdd8f0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cdd960
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cdd970
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdd9e0
    IPlayerTrade();
protected:
    // XP2 declaration 0x2cdda00
    static int32_t lCountOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x2cdda10
    static int32_t lGetOutgoingRouteCapacity(lua_State * L);
};

} // namespace GameCore::Lua
