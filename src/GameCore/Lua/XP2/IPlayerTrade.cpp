#include "GameCore/Lua/XP2/IPlayerTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerTrade.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebc60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerTrade.cpp",
            18, 51, 0) IPlayerTrade());
    }
}

// Linux XP2 RVA 0x2cebcd0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerTrade::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromTradePartners, 0, "lCalcFavorPerTurnFromTradePartners", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromTradePartners");
}

// Linux XP2 RVA 0x2cebd30
int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CalcFavorPerTurnFromTradePartners);
}

} // namespace GameCore::Lua::XP2
