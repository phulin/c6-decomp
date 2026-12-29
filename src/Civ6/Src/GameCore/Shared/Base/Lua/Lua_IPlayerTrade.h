#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Trade; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
public:
    // XP2 declaration 0x2cdd8f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdd970
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdd960
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6230
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdda00
    static int32 lCountOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x2cdda10
    static int32 lGetOutgoingRouteCapacity(lua_State * L);
};

} // namespace GameCore::Lua
