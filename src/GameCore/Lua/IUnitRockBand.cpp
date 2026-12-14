#include "GameCore/Lua/IUnitRockBand.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce65a0
void IUnitRockBand::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetLevel", lGetLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetAlbumSales", lGetAlbumSales);
    GameCore::Lua::detail::setMethod(L, t, "IsMaxLevel", lIsMaxLevel);
    GameCore::Lua::detail::setMethod(L, t, "IsMaxPromotions", lIsMaxPromotions);
}

// XP2 pending 0x2ce6670
int32_t IUnitRockBand::lGetLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce6670: mov    rsi,QWORD PTR [rip+0xe23901]        # 3b09f78 <GameCore::Unit::RockBand::GetLevel() const+0x1301de8>
    0x2ce6677: xor    edx,edx
    0x2ce6679: jmp    1f2a3a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::RockBand::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6670);
}

// XP2 pending 0x2ce6680
int32_t IUnitRockBand::lGetAlbumSales(lua_State * L) {
    /* XP2 assembly
    0x2ce6680: mov    rsi,QWORD PTR [rip+0xe233e1]        # 3b09a68 <GameCore::Unit::RockBand::GetAlbumSales() const+0xec4838>
    0x2ce6687: xor    edx,edx
    0x2ce6689: jmp    1f2a3a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::RockBand::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6680);
}

// XP2 pending 0x2ce6690
int32_t IUnitRockBand::lIsMaxLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce6690: mov    rsi,QWORD PTR [rip+0xe34a19]        # 3b1b0b0 <GameCore::Unit::RockBand::IsMaxLevel() const+0x1312f10>
    0x2ce6697: xor    edx,edx
    0x2ce6699: jmp    1e25450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::RockBand::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6690);
}

// XP2 pending 0x2ce66a0
int32_t IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    /* XP2 assembly
    0x2ce66a0: mov    rsi,QWORD PTR [rip+0xe25291]        # 3b0b938 <GameCore::Unit::RockBand::IsMaxPromotions() const+0x1303788>
    0x2ce66a7: xor    edx,edx
    0x2ce66a9: jmp    1e25450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::RockBand::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce66a0);
}

} // namespace GameCore::Lua
