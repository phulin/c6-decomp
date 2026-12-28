#include "GameCore/YieldTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerTrade.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27a8f60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.cpp",
            27, 51, 0) IPlayerTrade());
    }
}

// Linux XP2 RVA 0x27a8fe0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumOutgoingRoutes, 0, "lGetNumOutgoingRoutes", 0);
    lua_setfield(L, t, "GetNumOutgoingRoutes");
    hks_pushnamedcclosure(L, lGetOutgoingRouteCapacity, 0, "lGetOutgoingRouteCapacity", 0);
    lua_setfield(L, t, "GetOutgoingRouteCapacity");
    hks_pushnamedcclosure(L, lGetLandRangeRefuel, 0, "lGetLandRangeRefuel", 0);
    lua_setfield(L, t, "GetLandRangeRefuel");
    hks_pushnamedcclosure(L, lGetWaterRangeRefuel, 0, "lGetWaterRangeRefuel", 0);
    lua_setfield(L, t, "GetWaterRangeRefuel");
    hks_pushnamedcclosure(L, lGetInternationalYieldModifier, 0, "lGetInternationalYieldModifier", 0);
    lua_setfield(L, t, "GetInternationalYieldModifier");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {









} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9130
int32 IPlayerTrade::lGetInternationalYieldModifier(lua_State * L) {
    return BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(L, &GameCore::Cache::Player::Trade::GetInternationalYieldModifier);
}

} // namespace GameCore::Cache::Lua
