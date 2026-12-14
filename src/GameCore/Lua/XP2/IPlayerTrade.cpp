#include "GameCore/Lua/XP2/IPlayerTrade.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebc60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x2cebcd0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerTrade::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "CalcFavorPerTurnFromTradePartners", lCalcFavorPerTurnFromTradePartners);
}

// Linux XP2 RVA 0x2cebd10
IPlayerTrade::IPlayerTrade() = default;

// XP2 pending 0x2cebd30
int32_t IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    /* XP2 assembly
    0x2cebd30: mov    rsi,QWORD PTR [rip+0xe33539]        # 3b1f270 <GameCore::Player::Trade::CalcFavorPerTurnFromTradePartners() const+0xf890b0>
    0x2cebd37: xor    edx,edx
    0x2cebd39: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x2cebd30);
}

} // namespace GameCore::Lua::XP2
