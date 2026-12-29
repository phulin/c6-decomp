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

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
namespace GameCore::Lua {
inline int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Trade::GetOutgoingRouteCapacity);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTrade::lCountOutgoingRoutes(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CountOutgoingRoutes);
}
}
