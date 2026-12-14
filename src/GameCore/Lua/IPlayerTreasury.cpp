#include "GameCore/Lua/IPlayerTreasury.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cddb50
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetGoldYield", lGetGoldYield);
    GameCore::Lua::detail::setMethod(L, t, "GetGoldBalance", lGetGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "SetGoldBalance", lSetGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeGoldBalance", lChangeGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeGoldBalanceByPercentage", lChangeGoldBalanceByPercentage);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalMaintenance", lGetTotalMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingMaintenance", lGetBuildingMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictMaintenance", lGetDistrictMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitMaintenance", lGetUnitMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetWMDMaintenance", lGetWMDMaintenance);
}

// XP2 pending 0x2cddd20
int32_t IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State * L) {
    /* XP2 assembly
    0x2cddd20: push   r15
    0x2cddd22: push   r14
    0x2cddd24: push   rbx
    0x2cddd25: sub    rsp,0x10
    0x2cddd29: mov    rbx,rdi
    0x2cddd2c: mov    esi,0x1
    0x2cddd31: mov    edx,0x1
    0x2cddd36: call   1e70fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x2cddd3b: mov    r14,rax
    0x2cddd3e: test   r14,r14
    0x2cddd41: je     2cddd78
    0x2cddd43: mov    esi,0x2
    0x2cddd48: mov    rdi,rbx
    0x2cddd4b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cddd50: lea    r15,[rsp+0x8]
    0x2cddd55: mov    rdi,r15
    0x2cddd58: mov    esi,eax
    0x2cddd5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cddd5f: mov    rbx,rsp
    0x2cddd62: mov    rdi,rbx
    0x2cddd65: mov    rsi,r15
    0x2cddd68: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cddd6d: mov    rdi,r14
    0x2cddd70: mov    rsi,rbx
    0x2cddd73: call   1f444c0 <GameCore::Player::Treasury::MultiplyGoldBalance(FixedPointT<8u>)@plt>
    0x2cddd78: xor    eax,eax
    0x2cddd7a: add    rsp,0x10
    0x2cddd7e: pop    rbx
    0x2cddd7f: pop    r14
    0x2cddd81: pop    r15
    0x2cddd83: ret
    */
    xp2::unimplemented(0x2cddd20);
}

// XP2 pending 0x2cddda0
int32_t IPlayerTreasury::lGetGoldYield(lua_State * L) {
    /* XP2 assembly
    0x2cddda0: mov    rsi,QWORD PTR [rip+0xe40299]        # 3b1e040 <GameCore::Player::Treasury::GetGoldYield() const+0xf841b0>
    0x2cddda7: xor    edx,edx
    0x2cddda9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cddda0);
}

// XP2 pending 0x2cdddb0
int32_t IPlayerTreasury::lGetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddb0: mov    rsi,QWORD PTR [rip+0xe30d89]        # 3b0eb40 <GameCore::Player::Treasury::GetGoldBalance() const+0x1a9f440>
    0x2cdddb7: xor    edx,edx
    0x2cdddb9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdddb0);
}

// XP2 pending 0x2cdddc0
int32_t IPlayerTreasury::lSetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddc0: mov    rsi,QWORD PTR [rip+0xe2a6f9]        # 3b084c0 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)+0xf6e120>
    0x2cdddc7: xor    edx,edx
    0x2cdddc9: jmp    1f3bc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Treasury::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdddc0);
}

// XP2 pending 0x2cdddd0
int32_t IPlayerTreasury::lChangeGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddd0: mov    rsi,QWORD PTR [rip+0xe331c9]        # 3b10fa0 <GameCore::Player::Treasury::ChangeGoldBalance(FixedPointT<8u>)+0xf76d60>
    0x2cdddd7: xor    edx,edx
    0x2cdddd9: jmp    1f3bc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Treasury::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdddd0);
}

// XP2 pending 0x2cddde0
int32_t IPlayerTreasury::lGetTotalMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cddde0: mov    rsi,QWORD PTR [rip+0xe31731]        # 3b0f518 <GameCore::Player::Treasury::GetTotalMaintenance() const+0xf754a8>
    0x2cddde7: xor    edx,edx
    0x2cddde9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cddde0);
}

// XP2 pending 0x2cdddf0
int32_t IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdddf0: mov    rsi,QWORD PTR [rip+0xe3be81]        # 3b19c78 <GameCore::Player::Treasury::GetBuildingMaintenance() const+0xf7db58>
    0x2cdddf7: xor    edx,edx
    0x2cdddf9: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdddf0);
}

// XP2 pending 0x2cdde00
int32_t IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde00: mov    rsi,QWORD PTR [rip+0xe2f719]        # 3b0d520 <GameCore::Player::Treasury::GetDistrictMaintenance() const+0xf71270>
    0x2cdde07: xor    edx,edx
    0x2cdde09: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdde00);
}

// XP2 pending 0x2cdde10
int32_t IPlayerTreasury::lGetUnitMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde10: mov    rsi,QWORD PTR [rip+0xe2dd21]        # 3b0bb38 <GameCore::Player::Treasury::GetUnitMaintenance() const+0xf6f828>
    0x2cdde17: xor    edx,edx
    0x2cdde19: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdde10);
}

// XP2 pending 0x2cdde20
int32_t IPlayerTreasury::lGetWMDMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde20: mov    rsi,QWORD PTR [rip+0xe2de11]        # 3b0bc38 <GameCore::Player::Treasury::GetWMDMaintenance() const+0xf6f8c8>
    0x2cdde27: xor    edx,edx
    0x2cdde29: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdde20);
}

} // namespace GameCore::Lua
