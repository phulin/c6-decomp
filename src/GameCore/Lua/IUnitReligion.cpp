#include "GameCore/Lua/IUnitReligion.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce5a70
void IUnitReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousStrength", lGetReligiousStrength);
    GameCore::Lua::detail::setMethod(L, t, "ChangeReligiousStrength", lChangeReligiousStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionType", lGetReligionType);
    GameCore::Lua::detail::setMethod(L, t, "SetReligionType", lSetReligionType);
    GameCore::Lua::detail::setMethod(L, t, "GetSpreadCharges", lGetSpreadCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeSpreadCharges", lChangeSpreadCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousHealCharges", lGetReligiousHealCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeReligiousHealCharges", lChangeReligiousHealCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetNWDeferredCharges", lGetNWDeferredCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeNWDeferredCharges", lChangeNWDeferredCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetInitiationYield", lGetInitiationYield);
    GameCore::Lua::detail::setMethod(L, t, "SetInitiationYield", lSetInitiationYield);
    GameCore::Lua::detail::setMethod(L, t, "GetInitiationAmount", lGetInitiationAmount);
    GameCore::Lua::detail::setMethod(L, t, "SetInitiationAmount", lSetInitiationAmount);
    GameCore::Lua::detail::setMethod(L, t, "GetEvictPercent", lGetEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "SetEvictPercent", lSetEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "ChangeEvictPercent", lChangeEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "GetForeignSpreadModifier", lGetForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "SetForeignSpreadModifier", lSetForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "ChangeForeignSpreadModifier", lChangeForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "IsConvertsBarbarians", lIsConvertsBarbarians);
    GameCore::Lua::detail::setMethod(L, t, "SetConvertsBarbarians", lSetConvertsBarbarians);
    GameCore::Lua::detail::setMethod(L, t, "IsNoForeignSpread", lIsNoForeignSpread);
    GameCore::Lua::detail::setMethod(L, t, "SetNoForeignSpread", lSetNoForeignSpread);
    GameCore::Lua::detail::setMethod(L, t, "IsRelicUponDeath", lIsRelicUponDeath);
    GameCore::Lua::detail::setMethod(L, t, "SetRelicUponDeath", lSetRelicUponDeath);
}

// XP2 pending 0x2ce5f00
int32_t IUnitReligion::lSetReligionType(lua_State * L) {
    /* XP2 assembly
    0x2ce5f00: push   r14
    0x2ce5f02: push   rbx
    0x2ce5f03: push   rax
    0x2ce5f04: mov    rbx,rdi
    0x2ce5f07: mov    esi,0x1
    0x2ce5f0c: mov    edx,0x1
    0x2ce5f11: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce5f16: mov    r14,rax
    0x2ce5f19: test   r14,r14
    0x2ce5f1c: je     2ce5f42
    0x2ce5f1e: mov    rdi,rbx
    0x2ce5f21: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce5f26: cmp    eax,0x2
    0x2ce5f29: jl     2ce5f42
    0x2ce5f2b: mov    esi,0x2
    0x2ce5f30: mov    rdi,rbx
    0x2ce5f33: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce5f38: mov    rdi,r14
    0x2ce5f3b: mov    esi,eax
    0x2ce5f3d: call   1e8c400 <GameCore::Unit::Religion::SetReligionType(GameCore::ReligionTypes)@plt>
    0x2ce5f42: xor    eax,eax
    0x2ce5f44: add    rsp,0x8
    0x2ce5f48: pop    rbx
    0x2ce5f49: pop    r14
    0x2ce5f4b: ret
    */
    xp2::unimplemented(0x2ce5f00);
}

// XP2 pending 0x2ce5f60
int32_t IUnitReligion::lGetReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x2ce5f60: mov    rsi,QWORD PTR [rip+0xe236b1]        # 3b09618 <GameCore::Unit::Religion::GetReligiousStrength() const+0x19cc788>
    0x2ce5f67: xor    edx,edx
    0x2ce5f69: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5f60);
}

// XP2 pending 0x2ce5f70
int32_t IUnitReligion::lChangeReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x2ce5f70: mov    rsi,QWORD PTR [rip+0xe2ec91]        # 3b14c08 <GameCore::Unit::Religion::ChangeReligiousStrength(int)+0xe2e978>
    0x2ce5f77: xor    edx,edx
    0x2ce5f79: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce5f70);
}

// XP2 pending 0x2ce5f80
int32_t IUnitReligion::lGetReligionType(lua_State * L) {
    /* XP2 assembly
    0x2ce5f80: mov    rsi,QWORD PTR [rip+0xe27a79]        # 3b0da00 <GameCore::Unit::Religion::GetReligionType() const+0x19d0b80>
    0x2ce5f87: xor    edx,edx
    0x2ce5f89: jmp    1fa0850 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5f80);
}

// XP2 pending 0x2ce5f90
int32_t IUnitReligion::lGetSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5f90: mov    rsi,QWORD PTR [rip+0xe29009]        # 3b0efa0 <GameCore::Unit::Religion::GetSpreadCharges() const+0x19d22e0>
    0x2ce5f97: xor    edx,edx
    0x2ce5f99: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5f90);
}

// XP2 pending 0x2ce5fa0
int32_t IUnitReligion::lChangeSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fa0: mov    rsi,QWORD PTR [rip+0xe2cbb9]        # 3b12b60 <GameCore::Unit::Religion::ChangeSpreadCharges(int)+0xecead0>
    0x2ce5fa7: xor    edx,edx
    0x2ce5fa9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce5fa0);
}

// XP2 pending 0x2ce5fb0
int32_t IUnitReligion::lGetReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fb0: mov    rsi,QWORD PTR [rip+0xe260c9]        # 3b0c080 <GameCore::Unit::Religion::GetReligiousHealCharges() const+0x19cf0b0>
    0x2ce5fb7: xor    edx,edx
    0x2ce5fb9: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5fb0);
}

// XP2 pending 0x2ce5fc0
int32_t IUnitReligion::lChangeReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fc0: mov    rsi,QWORD PTR [rip+0xe3abd1]        # 3b20b98 <GameCore::Unit::Religion::ChangeReligiousHealCharges(int)+0xedca98>
    0x2ce5fc7: xor    edx,edx
    0x2ce5fc9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce5fc0);
}

// XP2 pending 0x2ce5fd0
int32_t IUnitReligion::lGetNWDeferredCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fd0: mov    rsi,QWORD PTR [rip+0xe34e49]        # 3b1ae20 <GameCore::Unit::Religion::GetNWDeferredCharges() const+0xf29f70>
    0x2ce5fd7: xor    edx,edx
    0x2ce5fd9: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5fd0);
}

// XP2 pending 0x2ce5fe0
int32_t IUnitReligion::lChangeNWDeferredCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fe0: mov    rsi,QWORD PTR [rip+0xe22709]        # 3b086f0 <GameCore::Unit::Religion::ChangeNWDeferredCharges(int)+0x16e5a10>
    0x2ce5fe7: xor    edx,edx
    0x2ce5fe9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce5fe0);
}

// XP2 pending 0x2ce5ff0
int32_t IUnitReligion::lGetInitiationYield(lua_State * L) {
    /* XP2 assembly
    0x2ce5ff0: mov    rsi,QWORD PTR [rip+0xe23511]        # 3b09508 <GameCore::Unit::Religion::GetInitiationYield() const+0xe231b8>
    0x2ce5ff7: xor    edx,edx
    0x2ce5ff9: jmp    1e0f210 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::YieldTypes>(lua_State*, GameCore::YieldTypes (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce5ff0);
}

// XP2 pending 0x2ce6000
int32_t IUnitReligion::lSetInitiationYield(lua_State * L) {
    /* XP2 assembly
    0x2ce6000: mov    rsi,QWORD PTR [rip+0xe37af9]        # 3b1db00 <GameCore::Unit::Religion::SetInitiationYield(GameCore::YieldTypes)+0x16faf50>
    0x2ce6007: xor    edx,edx
    0x2ce6009: jmp    1f1ebb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::YieldTypes>(lua_State*, void (GameCore::Unit::Religion::*)(GameCore::YieldTypes))@plt>
    */
    xp2::unimplemented(0x2ce6000);
}

// XP2 pending 0x2ce6010
int32_t IUnitReligion::lGetInitiationAmount(lua_State * L) {
    /* XP2 assembly
    0x2ce6010: mov    rsi,QWORD PTR [rip+0xe2a929]        # 3b10940 <GameCore::Unit::Religion::GetInitiationAmount() const+0xe2a570>
    0x2ce6017: xor    edx,edx
    0x2ce6019: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6010);
}

// XP2 pending 0x2ce6020
int32_t IUnitReligion::lSetInitiationAmount(lua_State * L) {
    /* XP2 assembly
    0x2ce6020: mov    rsi,QWORD PTR [rip+0xe28701]        # 3b0e728 <GameCore::Unit::Religion::SetInitiationAmount(int)+0x16ebb68>
    0x2ce6027: xor    edx,edx
    0x2ce6029: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce6020);
}

// XP2 pending 0x2ce6030
int32_t IUnitReligion::lGetEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6030: mov    rsi,QWORD PTR [rip+0xe25891]        # 3b0b8c8 <GameCore::Unit::Religion::GetEvictPercent() const+0x19cebd8>
    0x2ce6037: xor    edx,edx
    0x2ce6039: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6030);
}

// XP2 pending 0x2ce6040
int32_t IUnitReligion::lSetEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6040: mov    rsi,QWORD PTR [rip+0xe2b5f1]        # 3b11638 <GameCore::Unit::Religion::SetEvictPercent(int)+0xe2b258>
    0x2ce6047: xor    edx,edx
    0x2ce6049: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce6040);
}

// XP2 pending 0x2ce6050
int32_t IUnitReligion::lChangeEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6050: mov    rsi,QWORD PTR [rip+0xe26499]        # 3b0c4f0 <GameCore::Unit::Religion::ChangeEvictPercent(int)+0x16e9cb0>
    0x2ce6057: xor    edx,edx
    0x2ce6059: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce6050);
}

// XP2 pending 0x2ce6060
int32_t IUnitReligion::lGetForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6060: mov    rsi,QWORD PTR [rip+0xe38151]        # 3b1e1b8 <GameCore::Unit::Religion::GetForeignSpreadModifier() const+0xe37dc8>
    0x2ce6067: xor    edx,edx
    0x2ce6069: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6060);
}

// XP2 pending 0x2ce6070
int32_t IUnitReligion::lSetForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6070: mov    rsi,QWORD PTR [rip+0xe22e99]        # 3b08f10 <GameCore::Unit::Religion::SetForeignSpreadModifier(int)+0xe22b10>
    0x2ce6077: xor    edx,edx
    0x2ce6079: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce6070);
}

// XP2 pending 0x2ce6080
int32_t IUnitReligion::lChangeForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6080: mov    rsi,QWORD PTR [rip+0xe281d1]        # 3b0e258 <GameCore::Unit::Religion::ChangeForeignSpreadModifier(int)+0x16eb938>
    0x2ce6087: xor    edx,edx
    0x2ce6089: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce6080);
}

// XP2 pending 0x2ce6090
int32_t IUnitReligion::lIsConvertsBarbarians(lua_State * L) {
    /* XP2 assembly
    0x2ce6090: mov    rsi,QWORD PTR [rip+0xe2b149]        # 3b111e0 <GameCore::Unit::Religion::IsConvertsBarbarians() const+0xe2ad80>
    0x2ce6097: xor    edx,edx
    0x2ce6099: jmp    1e9db30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce6090);
}

// XP2 pending 0x2ce60a0
int32_t IUnitReligion::lSetConvertsBarbarians(lua_State * L) {
    /* XP2 assembly
    0x2ce60a0: mov    rsi,QWORD PTR [rip+0xe29e81]        # 3b0ff28 <GameCore::Unit::Religion::SetConvertsBarbarians(bool)+0x16ed828>
    0x2ce60a7: xor    edx,edx
    0x2ce60a9: jmp    1eb90b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Religion::*)(bool))@plt>
    */
    xp2::unimplemented(0x2ce60a0);
}

// XP2 pending 0x2ce60b0
int32_t IUnitReligion::lIsNoForeignSpread(lua_State * L) {
    /* XP2 assembly
    0x2ce60b0: mov    rsi,QWORD PTR [rip+0xe21c81]        # 3b07d38 <GameCore::Unit::Religion::IsNoForeignSpread() const+0x1a27428>
    0x2ce60b7: xor    edx,edx
    0x2ce60b9: jmp    1e9db30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce60b0);
}

// XP2 pending 0x2ce60c0
int32_t IUnitReligion::lSetNoForeignSpread(lua_State * L) {
    /* XP2 assembly
    0x2ce60c0: mov    rsi,QWORD PTR [rip+0xe22bc9]        # 3b08c90 <GameCore::Unit::Religion::SetNoForeignSpread(bool)+0x16e5f70>
    0x2ce60c7: xor    edx,edx
    0x2ce60c9: jmp    1eb90b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Religion::*)(bool))@plt>
    */
    xp2::unimplemented(0x2ce60c0);
}

// XP2 pending 0x2ce60d0
int32_t IUnitReligion::lIsRelicUponDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce60d0: mov    rsi,QWORD PTR [rip+0xe28dd9]        # 3b0eeb0 <GameCore::Unit::Religion::IsRelicUponDeath() const+0x122ea80>
    0x2ce60d7: xor    edx,edx
    0x2ce60d9: jmp    1ea6140 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::RelicSource>(lua_State*, GameCore::RelicSource (GameCore::Unit::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce60d0);
}

// XP2 pending 0x2ce60e0
int32_t IUnitReligion::lSetRelicUponDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce60e0: mov    rsi,QWORD PTR [rip+0xe39529]        # 3b1f610 <GameCore::Unit::Religion::SetRelicUponDeath(GameCore::RelicSource)+0x16fc590>
    0x2ce60e7: xor    edx,edx
    0x2ce60e9: jmp    1fb4fe0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::RelicSource>(lua_State*, void (GameCore::Unit::Religion::*)(GameCore::RelicSource))@plt>
    */
    xp2::unimplemented(0x2ce60e0);
}

} // namespace GameCore::Lua
