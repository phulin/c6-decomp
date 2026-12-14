#include "GameCore/Lua/IPlayerTrade.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdd8f0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x2cdd970
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CountOutgoingRoutes", lCountOutgoingRoutes);
    GameCore::Lua::detail::setMethod(L, t, "GetOutgoingRouteCapacity", lGetOutgoingRouteCapacity);
}

// Linux XP2 RVA 0x2cdd9e0
IPlayerTrade::IPlayerTrade() = default;

// XP2 pending 0x2cdda00
int32_t IPlayerTrade::lCountOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x2cdda00: mov    rsi,QWORD PTR [rip+0xe36921]        # 3b14328 <GameCore::Player::Trade::CountOutgoingRoutes() const+0xf7e558>
    0x2cdda07: xor    edx,edx
    0x2cdda09: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdda00);
}

// XP2 pending 0x2cdda10
int32_t IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    /* XP2 assembly
    0x2cdda10: mov    rsi,QWORD PTR [rip+0xe372c1]        # 3b14cd8 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const+0xf7ef18>
    0x2cdda17: xor    edx,edx
    0x2cdda19: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdda10);
}

} // namespace GameCore::Lua
