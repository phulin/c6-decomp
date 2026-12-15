#include "GameCore/Cache/Lua/IPlayerTrade.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8f60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x27a8fe0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetNumOutgoingRoutes", lGetNumOutgoingRoutes);
    GameCore::Lua::detail::setMethod(L, t, "GetOutgoingRouteCapacity", lGetOutgoingRouteCapacity);
    GameCore::Lua::detail::setMethod(L, t, "GetLandRangeRefuel", lGetLandRangeRefuel);
    GameCore::Lua::detail::setMethod(L, t, "GetWaterRangeRefuel", lGetWaterRangeRefuel);
    GameCore::Lua::detail::setMethod(L, t, "GetInternationalYieldModifier", lGetInternationalYieldModifier);
}

// Linux XP2 RVA 0x27a90d0
IPlayerTrade::IPlayerTrade() = default;

// XP2 pending 0x27a90f0
int32_t IPlayerTrade::lGetNumOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x27a90f0: mov    rsi,QWORD PTR [rip+0x1361289]        # 3b0a380 <GameCore::Cache::Player::Trade::GetNumOutgoingRoutes() const+0x131b450>
    0x27a90f7: xor    edx,edx
    0x27a90f9: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x27a90f0);
}

// XP2 pending 0x27a9100
int32_t IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    /* XP2 assembly
    0x27a9100: mov    rsi,QWORD PTR [rip+0x13663d1]        # 3b0f4d8 <GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity() const+0x1320598>
    0x27a9107: xor    edx,edx
    0x27a9109: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9100);
}

// XP2 pending 0x27a9110
int32_t IPlayerTrade::lGetLandRangeRefuel(lua_State * L) {
    /* XP2 assembly
    0x27a9110: mov    rsi,QWORD PTR [rip+0x1376599]        # 3b1f6b0 <GameCore::Cache::Player::Trade::GetLandRangeRefuel() const+0x1330750>
    0x27a9117: xor    edx,edx
    0x27a9119: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9110);
}

// XP2 pending 0x27a9120
int32_t IPlayerTrade::lGetWaterRangeRefuel(lua_State * L) {
    /* XP2 assembly
    0x27a9120: mov    rsi,QWORD PTR [rip+0x136a6c1]        # 3b137e8 <GameCore::Cache::Player::Trade::GetWaterRangeRefuel() const+0x1324878>
    0x27a9127: xor    edx,edx
    0x27a9129: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9120);
}

// XP2 pending 0x27a9130
int32_t IPlayerTrade::lGetInternationalYieldModifier(lua_State * L) {
    /* XP2 assembly
    0x27a9130: mov    rsi,QWORD PTR [rip+0x135d579]        # 3b066b0 <GameCore::Cache::Player::Trade::GetInternationalYieldModifier(GameCore::YieldTypes) const+0x1317730>
    0x27a9137: xor    edx,edx
    0x27a9139: jmp    1fa4960 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Trade::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x27a9130);
}

// Linux XP2 RVA 0x279e960
const char* IPlayerTrade::GetTypeName() { return "CachePlayerTrade"; }

// Linux XP2 RVA 0x27a8fd0
void IPlayerTrade::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
