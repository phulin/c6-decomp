#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerTrade.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerTrade.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28144b0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IPlayerTrade.cpp"),
            19, 51, 0) IPlayerTrade());
    }
}

// Linux XP2 RVA 0x2814520
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerTrade::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromTradePartners, 0, "lCalcFavorPerTurnFromTradePartners", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromTradePartners");
}

} // namespace GameCore::Cache::Lua::XP2
