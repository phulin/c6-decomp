#include "GameCore/Lua/IPlayerReligion.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdbca0
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetFaithYield", lGetFaithYield);
    GameCore::Lua::detail::setMethod(L, t, "GetFaithBalance", lGetFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "SetFaithBalance", lSetFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeFaithBalance", lChangeFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "HasLaunchedInquisition", lHasLaunchedInquisition);
    GameCore::Lua::detail::setMethod(L, t, "GetPantheon", lGetPantheon);
    GameCore::Lua::detail::setMethod(L, t, "CanCreatePantheon", lCanCreatePantheon);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionInMajorityOfCities", lGetReligionInMajorityOfCities);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionTypeCreated", lGetReligionTypeCreated);
    GameCore::Lua::detail::setMethod(L, t, "SetHolyCity", lSetHolyCity);
    GameCore::Lua::detail::setMethod(L, t, "ChangeNumBeliefsEarned", lChangeNumBeliefsEarned);
}

// XP2 pending 0x2cdbe90
int32_t IPlayerReligion::lSetHolyCity(lua_State * L) {
    /* XP2 assembly
    0x2cdbe90: push   r14
    0x2cdbe92: push   rbx
    0x2cdbe93: push   rax
    0x2cdbe94: mov    rbx,rdi
    0x2cdbe97: mov    esi,0x1
    0x2cdbe9c: mov    edx,0x1
    0x2cdbea1: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdbea6: mov    r14,rax
    0x2cdbea9: mov    esi,0x2
    0x2cdbeae: mov    rdi,rbx
    0x2cdbeb1: call   1ee9aa0 <GameCore::Lua::Utility::GetCityInstance(lua_State*, int)@plt>
    0x2cdbeb6: mov    rdi,r14
    0x2cdbeb9: mov    rsi,rax
    0x2cdbebc: call   1e92c80 <GameCore::Player::Religion::SetHolyCity(GameCore::City::Instance*)@plt>
    0x2cdbec1: xor    eax,eax
    0x2cdbec3: add    rsp,0x8
    0x2cdbec7: pop    rbx
    0x2cdbec8: pop    r14
    0x2cdbeca: ret
    */
    xp2::unimplemented(0x2cdbe90);
}

// XP2 pending 0x2cdbed0
int32_t IPlayerReligion::lChangeNumBeliefsEarned(lua_State * L) {
    /* XP2 assembly
    0x2cdbed0: push   r14
    0x2cdbed2: push   rbx
    0x2cdbed3: push   rax
    0x2cdbed4: mov    rbx,rdi
    0x2cdbed7: mov    esi,0x1
    0x2cdbedc: mov    edx,0x1
    0x2cdbee1: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdbee6: mov    r14,rax
    0x2cdbee9: mov    esi,0x2
    0x2cdbeee: mov    rdi,rbx
    0x2cdbef1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdbef6: mov    rdi,r14
    0x2cdbef9: mov    esi,eax
    0x2cdbefb: call   1ef5cd0 <GameCore::Player::Religion::ChangeNumBeliefsEarned(int)@plt>
    0x2cdbf00: xor    eax,eax
    0x2cdbf02: add    rsp,0x8
    0x2cdbf06: pop    rbx
    0x2cdbf07: pop    r14
    0x2cdbf09: ret
    */
    xp2::unimplemented(0x2cdbed0);
}

// XP2 pending 0x2cdbf20
int32_t IPlayerReligion::lGetFaithYield(lua_State * L) {
    /* XP2 assembly
    0x2cdbf20: mov    rsi,QWORD PTR [rip+0xe430d9]        # 3b1f000 <GameCore::Player::Religion::GetFaithYield() const+0xfbfb00>
    0x2cdbf27: xor    edx,edx
    0x2cdbf29: jmp    1edee30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbf20);
}

// XP2 pending 0x2cdbf30
int32_t IPlayerReligion::lGetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf30: mov    rsi,QWORD PTR [rip+0xe44d41]        # 3b20c78 <GameCore::Player::Religion::GetFaithBalance() const+0x1a421d8>
    0x2cdbf37: xor    edx,edx
    0x2cdbf39: jmp    1edee30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbf30);
}

// XP2 pending 0x2cdbf40
int32_t IPlayerReligion::lSetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf40: mov    rsi,QWORD PTR [rip+0xe39e79]        # 3b15dc0 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)+0xfb5040>
    0x2cdbf47: xor    edx,edx
    0x2cdbf49: jmp    1f05270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Religion::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdbf40);
}

// XP2 pending 0x2cdbf50
int32_t IPlayerReligion::lChangeFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf50: mov    rsi,QWORD PTR [rip+0xe390e1]        # 3b15038 <GameCore::Player::Religion::ChangeFaithBalance(FixedPointT<8u>)+0xfb5568>
    0x2cdbf57: xor    edx,edx
    0x2cdbf59: jmp    1f05270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Religion::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdbf50);
}

// XP2 pending 0x2cdbf60
int32_t IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    /* XP2 assembly
    0x2cdbf60: mov    rsi,QWORD PTR [rip+0xe35cf1]        # 3b11c58 <GameCore::Player::Religion::HasLaunchedInquisition() const+0xfb09c8>
    0x2cdbf67: xor    edx,edx
    0x2cdbf69: jmp    1fb41e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbf60);
}

// XP2 pending 0x2cdbf70
int32_t IPlayerReligion::lGetPantheon(lua_State * L) {
    /* XP2 assembly
    0x2cdbf70: mov    rsi,QWORD PTR [rip+0xe32a99]        # 3b0ea10 <GameCore::Player::Religion::GetPantheon() const+0xfada20>
    0x2cdbf77: xor    edx,edx
    0x2cdbf79: jmp    1fa7a80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbf70);
}

// XP2 pending 0x2cdbf80
int32_t IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    /* XP2 assembly
    0x2cdbf80: mov    rsi,QWORD PTR [rip+0xe31f89]        # 3b0df10 <GameCore::Player::Religion::CanCreatePantheon(bool) const+0xfae3f0>
    0x2cdbf87: xor    edx,edx
    0x2cdbf89: jmp    1f47310 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<bool, bool>(lua_State*, bool (GameCore::Player::Religion::*)(bool) const)@plt>
    */
    xp2::unimplemented(0x2cdbf80);
}

// XP2 pending 0x2cdbf90
int32_t IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    /* XP2 assembly
    0x2cdbf90: mov    rsi,QWORD PTR [rip+0xe3ad31]        # 3b16cc8 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const+0xfb7e78>
    0x2cdbf97: xor    edx,edx
    0x2cdbf99: jmp    1fb3970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbf90);
}

// XP2 pending 0x2cdbfa0
int32_t IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    /* XP2 assembly
    0x2cdbfa0: mov    rsi,QWORD PTR [rip+0xe363f1]        # 3b12398 <GameCore::Player::Religion::GetReligionTypeCreated() const+0xfb3578>
    0x2cdbfa7: xor    edx,edx
    0x2cdbfa9: jmp    1fb3970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdbfa0);
}

} // namespace GameCore::Lua
