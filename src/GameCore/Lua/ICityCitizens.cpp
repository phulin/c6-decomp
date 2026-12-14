#include "GameCore/Lua/ICityCitizens.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4430
void ICityCitizens::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsYieldFavored", lIsYieldFavored);
    GameCore::Lua::detail::setMethod(L, t, "IsYieldDisfavored", lIsYieldDisfavored);
    GameCore::Lua::detail::setMethod(L, t, "SetFavoredYield", lSetFavoredYield);
    GameCore::Lua::detail::setMethod(L, t, "SetDisfavoredYield", lSetDisfavoredYield);
}

// XP2 pending 0x2ca4500
int32_t ICityCitizens::lIsYieldFavored(lua_State * L) {
    /* XP2 assembly
    0x2ca4500: mov    rsi,QWORD PTR [rip+0xe63929]        # 3b07e30 <GameCore::City::Citizens::IsYieldFavored(GameCore::YieldTypes) const+0x1298340>
    0x2ca4507: xor    edx,edx
    0x2ca4509: jmp    1e4efb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca4500);
}

// XP2 pending 0x2ca4510
int32_t ICityCitizens::lIsYieldDisfavored(lua_State * L) {
    /* XP2 assembly
    0x2ca4510: mov    rsi,QWORD PTR [rip+0xe76d69]        # 3b1b280 <GameCore::City::Citizens::IsYieldDisfavored(GameCore::YieldTypes) const+0x12ab770>
    0x2ca4517: xor    edx,edx
    0x2ca4519: jmp    1e4efb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca4510);
}

// XP2 pending 0x2ca4520
int32_t ICityCitizens::lSetFavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2ca4520: mov    rsi,QWORD PTR [rip+0xe76219]        # 3b1a740 <GameCore::City::Citizens::SetFavoredYield(GameCore::YieldTypes, bool)+0x12aad10>
    0x2ca4527: xor    edx,edx
    0x2ca4529: jmp    1e50340 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State*, void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool))@plt>
    */
    xp2::unimplemented(0x2ca4520);
}

// XP2 pending 0x2ca4530
int32_t ICityCitizens::lSetDisfavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2ca4530: mov    rsi,QWORD PTR [rip+0xe6d761]        # 3b11c98 <GameCore::City::Citizens::SetDisfavoredYield(GameCore::YieldTypes, bool)+0x12a2208>
    0x2ca4537: xor    edx,edx
    0x2ca4539: jmp    1e50340 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State*, void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool))@plt>
    */
    xp2::unimplemented(0x2ca4530);
}

} // namespace GameCore::Lua
