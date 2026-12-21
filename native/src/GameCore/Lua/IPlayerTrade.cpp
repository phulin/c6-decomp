#include "GameCore/Lua/IPlayerTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Trade.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6230
const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }

// Linux XP2 RVA 0x2cdd960
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdd8f0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTrade.cpp",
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

// Linux XP2 RVA 0x2cdda10
int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Trade::GetOutgoingRouteCapacity);
}

// Linux XP2 RVA 0x2cdda00
int32 IPlayerTrade::lCountOutgoingRoutes(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CountOutgoingRoutes);
}

} // namespace GameCore::Lua
