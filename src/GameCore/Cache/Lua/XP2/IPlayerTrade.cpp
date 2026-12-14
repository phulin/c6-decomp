#include "GameCore/Cache/Lua/XP2/IPlayerTrade.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28144b0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x2814520
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerTrade::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "CalcFavorPerTurnFromTradePartners", lCalcFavorPerTurnFromTradePartners);
}

// Linux XP2 RVA 0x2814560
IPlayerTrade::IPlayerTrade() = default;

// XP2 pending 0x2814580
int32_t IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    /* XP2 assembly
    0x2814580: mov    rsi,QWORD PTR [rip+0x12f2541]        # 3b06ac8 <GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners() const+0x1317b78>
    0x2814587: xor    edx,edx
    0x2814589: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x2814580);
}

} // namespace GameCore::Cache::Lua::XP2
