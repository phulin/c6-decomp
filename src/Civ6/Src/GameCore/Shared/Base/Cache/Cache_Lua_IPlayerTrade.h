#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Trade; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
public:
    // XP2 declaration 0x27a8f60
    static void Register(lua_State * L);
    // XP2 declaration 0x27a8fe0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a8fd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e960
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a90f0
    static int32 lGetNumOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x27a9100
    static int32 lGetOutgoingRouteCapacity(lua_State * L);
    // XP2 declaration 0x27a9110
    static int32 lGetLandRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9120
    static int32 lGetWaterRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9130
    static int32 lGetInternationalYieldModifier(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "CachePlayerTrade"; }
}

namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetLandRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetLandRangeRefuel);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetNumOutgoingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetNumOutgoingRoutes);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetWaterRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetWaterRangeRefuel);
}
}

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9130
inline int32 IPlayerTrade::lGetInternationalYieldModifier(lua_State * L) {
    return BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(L, &GameCore::Cache::Player::Trade::GetInternationalYieldModifier);
}

} // namespace GameCore::Cache::Lua
