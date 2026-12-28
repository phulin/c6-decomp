#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28144b0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerTrade.cpp",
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

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2814580
int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners);
}

} // namespace GameCore::Cache::Lua::XP2
