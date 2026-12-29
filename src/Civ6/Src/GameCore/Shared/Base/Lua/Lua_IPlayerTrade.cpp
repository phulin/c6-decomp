#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTrade.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerTrade.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdd8f0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IPlayerTrade.cpp"),
            26, 51, 0) IPlayerTrade());
    }
}

// Linux XP2 RVA 0x2cdd970
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCountOutgoingRoutes, 0, "lCountOutgoingRoutes", 0);
    lua_setfield(L, t, "CountOutgoingRoutes");
    hks_pushnamedcclosure(L, lGetOutgoingRouteCapacity, 0, "lGetOutgoingRouteCapacity", 0);
    lua_setfield(L, t, "GetOutgoingRouteCapacity");
}

} // namespace GameCore::Lua
