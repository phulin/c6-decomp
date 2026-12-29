#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade> {
public:
    // XP2 declaration 0x277f830
    static void Register(lua_State * L);
    // XP2 declaration 0x277f8b0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277f8a0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773ea0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277f9d0
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x277fe90
    static int32 lHasActiveTradingPost(lua_State * L);
    // XP2 declaration 0x277fea0
    static int32 lHasInactiveTradingPost(lua_State * L);
    // XP2 declaration 0x277fa00
    static int32 lGetOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x277fa70
    static int32 lGetIncomingRoutes(lua_State * L);
    // XP2 declaration 0x277fae0
    static int32 lHasTradeRouteFrom(lua_State * L);
    // XP2 declaration 0x277fbc0
    static int32 lRoutesHelper(lua_State * L, const GameCore::Cache::City::Trade::RoutesVector & routes);
    // XP2 declaration 0x277fd90
    static int32 lRouteYieldsHelper(lua_State * L, const eastl::vector<FixedPointT<8>, eastl::allocator> & yields);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * ICityTrade::GetTypeName() { return "CacheCityTrade"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void ICityTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityTrade::lHasActiveTradingPost(lua_State* L) {
    return BasicLuaMethod(L, &City::Trade::HasActiveTradingPost);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityTrade::lHasInactiveTradingPost(lua_State* L) {
    return BasicLuaMethod(L, &City::Trade::HasInactiveTradingPost);
}
}
