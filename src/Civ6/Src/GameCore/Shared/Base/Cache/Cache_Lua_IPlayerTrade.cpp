#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8f60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerTrade.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerTrade.cpp"),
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

// Linux XP2 RVA 0x27a8fd0
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
