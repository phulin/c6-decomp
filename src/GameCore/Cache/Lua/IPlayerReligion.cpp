#include "GameCore/Cache/Lua/IPlayerReligion.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a66c0
void IPlayerReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerReligion>();
}

// Linux XP2 RVA 0x27a6740
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetFaithYield", lGetFaithYield);
    GameCore::Lua::detail::setMethod(L, t, "GetFaithYieldToolTip", lGetFaithYieldToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetFaithBalance", lGetFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionTypeCreated", lGetReligionTypeCreated);
    GameCore::Lua::detail::setMethod(L, t, "GetPantheon", lGetPantheon);
    GameCore::Lua::detail::setMethod(L, t, "CanCreatePantheon", lCanCreatePantheon);
    GameCore::Lua::detail::setMethod(L, t, "HasReligiousFoundingUnit", lHasReligiousFoundingUnit);
    GameCore::Lua::detail::setMethod(L, t, "HasLaunchedInquisition", lHasLaunchedInquisition);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionInMajorityOfCities", lGetReligionInMajorityOfCities);
    GameCore::Lua::detail::setMethod(L, t, "GetNumBeliefsEarned", lGetNumBeliefsEarned);
    GameCore::Lua::detail::setMethod(L, t, "GetHolyCityID", lGetHolyCityID);
    GameCore::Lua::detail::setMethod(L, t, "CanAfford", lCanAfford);
}

// XP2 pending 0x27a6960
int32_t IPlayerReligion::lGetHolyCityID(lua_State * L) {
    /* XP2 assembly
    0x27a6960: push   r14
    0x27a6962: push   rbx
    0x27a6963: push   rax
    0x27a6964: mov    rbx,rdi
    0x27a6967: mov    esi,0x1
    0x27a696c: mov    edx,0x1
    0x27a6971: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6976: mov    r14,rsp
    0x27a6979: mov    rdi,r14
    0x27a697c: mov    rsi,rax
    0x27a697f: call   1e58e90 <GameCore::Cache::Player::Religion::GetHolyCityID() const@plt>
    0x27a6984: mov    rdi,rbx
    0x27a6987: mov    rsi,r14
    0x27a698a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27a698f: mov    eax,0x1
    0x27a6994: add    rsp,0x8
    0x27a6998: pop    rbx
    0x27a6999: pop    r14
    0x27a699b: ret
    */
    xp2::unimplemented(0x27a6960);
}

// XP2 pending 0x27a69a0
int32_t IPlayerReligion::lCanAfford(lua_State * L) {
    /* XP2 assembly
    0x27a69a0: push   rbp
    0x27a69a1: push   r15
    0x27a69a3: push   r14
    0x27a69a5: push   rbx
    0x27a69a6: push   rax
    0x27a69a7: mov    rbx,rdi
    0x27a69aa: mov    esi,0x1
    0x27a69af: mov    edx,0x1
    0x27a69b4: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a69b9: mov    r14,rax
    0x27a69bc: mov    esi,0x2
    0x27a69c1: mov    rdi,rbx
    0x27a69c4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a69c9: mov    r15d,eax
    0x27a69cc: mov    esi,0x3
    0x27a69d1: mov    rdi,rbx
    0x27a69d4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a69d9: mov    ebp,eax
    0x27a69db: mov    esi,0x4
    0x27a69e0: mov    rdi,rbx
    0x27a69e3: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27a69e8: test   eax,eax
    0x27a69ea: je     27a69fd
    0x27a69ec: mov    esi,0x4
    0x27a69f1: mov    rdi,rbx
    0x27a69f4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a69f9: mov    ecx,eax
    0x27a69fb: jmp    27a69ff
    0x27a69fd: xor    ecx,ecx
    0x27a69ff: mov    rdi,r14
    0x27a6a02: mov    esi,r15d
    0x27a6a05: mov    edx,ebp
    0x27a6a07: call   1eb5c90 <GameCore::Cache::Player::Religion::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x27a6a0c: movzx  esi,al
    0x27a6a0f: mov    rdi,rbx
    0x27a6a12: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a6a17: mov    eax,0x1
    0x27a6a1c: add    rsp,0x8
    0x27a6a20: pop    rbx
    0x27a6a21: pop    r14
    0x27a6a23: pop    r15
    0x27a6a25: pop    rbp
    0x27a6a26: ret
    */
    xp2::unimplemented(0x27a69a0);
}

// Linux XP2 RVA 0x27a6a30
IPlayerReligion::IPlayerReligion() = default;

// XP2 pending 0x27a6a50
int32_t IPlayerReligion::lGetFaithYield(lua_State * L) {
    /* XP2 assembly
    0x27a6a50: mov    rsi,QWORD PTR [rip+0x1367e59]        # 3b0e8b0 <GameCore::Cache::Player::Religion::GetFaithYield() const+0x1328ff0>
    0x27a6a57: xor    edx,edx
    0x27a6a59: jmp    1ee7290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6a50);
}

// XP2 pending 0x27a6a60
int32_t IPlayerReligion::lGetFaithYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a6a60: mov    rsi,QWORD PTR [rip+0x136c4b1]        # 3b12f18 <GameCore::Cache::Player::Religion::GetFaithYieldToolTip() const+0x132d638>
    0x27a6a67: xor    edx,edx
    0x27a6a69: jmp    1f0f650 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6a60);
}

// XP2 pending 0x27a6a70
int32_t IPlayerReligion::lGetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x27a6a70: mov    rsi,QWORD PTR [rip+0x136a341]        # 3b10db8 <GameCore::Cache::Player::Religion::GetFaithBalance() const+0x132b4b8>
    0x27a6a77: xor    edx,edx
    0x27a6a79: jmp    1ee7290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6a70);
}

// XP2 pending 0x27a6a80
int32_t IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    /* XP2 assembly
    0x27a6a80: mov    rsi,QWORD PTR [rip+0x137a659]        # 3b210e0 <GameCore::Cache::Player::Religion::GetReligionTypeCreated() const+0x133b7c0>
    0x27a6a87: xor    edx,edx
    0x27a6a89: jmp    1e4ac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6a80);
}

// XP2 pending 0x27a6a90
int32_t IPlayerReligion::lGetPantheon(lua_State * L) {
    /* XP2 assembly
    0x27a6a90: mov    rsi,QWORD PTR [rip+0x1378b99]        # 3b1f630 <GameCore::Cache::Player::Religion::GetPantheon() const+0x1339d00>
    0x27a6a97: xor    edx,edx
    0x27a6a99: jmp    1f0e290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6a90);
}

// XP2 pending 0x27a6aa0
int32_t IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    /* XP2 assembly
    0x27a6aa0: mov    rsi,QWORD PTR [rip+0x1364a51]        # 3b0b4f8 <GameCore::Cache::Player::Religion::CanCreatePantheon() const+0x1325bb8>
    0x27a6aa7: xor    edx,edx
    0x27a6aa9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6aa0);
}

// XP2 pending 0x27a6ab0
int32_t IPlayerReligion::lHasReligiousFoundingUnit(lua_State * L) {
    /* XP2 assembly
    0x27a6ab0: mov    rsi,QWORD PTR [rip+0x13627c9]        # 3b09280 <GameCore::Cache::Player::Religion::HasReligiousFoundingUnit() const+0x1323930>
    0x27a6ab7: xor    edx,edx
    0x27a6ab9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6ab0);
}

// XP2 pending 0x27a6ac0
int32_t IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    /* XP2 assembly
    0x27a6ac0: mov    rsi,QWORD PTR [rip+0x1368611]        # 3b0f0d8 <GameCore::Cache::Player::Religion::HasLaunchedInquisition() const+0x1329778>
    0x27a6ac7: xor    edx,edx
    0x27a6ac9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6ac0);
}

// XP2 pending 0x27a6ad0
int32_t IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    /* XP2 assembly
    0x27a6ad0: mov    rsi,QWORD PTR [rip+0x1363891]        # 3b0a368 <GameCore::Cache::Player::Religion::GetReligionInMajorityOfCities() const+0x13249f8>
    0x27a6ad7: xor    edx,edx
    0x27a6ad9: jmp    1e4ac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6ad0);
}

// XP2 pending 0x27a6ae0
int32_t IPlayerReligion::lGetNumBeliefsEarned(lua_State * L) {
    /* XP2 assembly
    0x27a6ae0: mov    rsi,QWORD PTR [rip+0x13656a9]        # 3b0c190 <GameCore::Cache::Player::Religion::GetNumBeliefsEarned() const+0x1326810>
    0x27a6ae7: xor    edx,edx
    0x27a6ae9: jmp    1e3be00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27a6ae0);
}

// Linux XP2 RVA 0x279e950
const char* IPlayerReligion::GetTypeName() { return "CachePlayerReligion"; }

// Linux XP2 RVA 0x27a6730
void IPlayerReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
