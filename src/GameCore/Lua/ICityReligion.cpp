#include "GameCore/Lua/ICityReligion.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5f60
void ICityReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetMajorityReligion", lGetMajorityReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetActivePantheon", lGetActivePantheon);
    GameCore::Lua::detail::setMethod(L, t, "GetNumFollowers", lGetNumFollowers);
    GameCore::Lua::detail::setMethod(L, t, "AddOneFollower", lAddOneFollower);
    GameCore::Lua::detail::setMethod(L, t, "SetAllCityToReligion", lSetAllCityToReligion);
    GameCore::Lua::detail::setMethod(L, t, "AddReligiousPressure", lAddReligiousPressure);
    GameCore::Lua::detail::setMethod(L, t, "RemoveOtherReligions", lRemoveOtherReligions);
    GameCore::Lua::detail::setMethod(L, t, "RemovePressureOneReligion", lRemovePressureOneReligion);
}

// XP2 pending 0x2ca60d0
int32_t ICityReligion::lGetNumFollowers(lua_State * L) {
    /* XP2 assembly
    0x2ca60d0: push   r14
    0x2ca60d2: push   rbx
    0x2ca60d3: push   rax
    0x2ca60d4: mov    rbx,rdi
    0x2ca60d7: mov    esi,0x1
    0x2ca60dc: mov    edx,0x1
    0x2ca60e1: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca60e6: mov    r14,rax
    0x2ca60e9: mov    esi,0x2
    0x2ca60ee: mov    rdi,rbx
    0x2ca60f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca60f6: mov    rdi,r14
    0x2ca60f9: mov    esi,eax
    0x2ca60fb: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x2ca6100: mov    rdi,rbx
    0x2ca6103: mov    esi,eax
    0x2ca6105: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca610a: mov    eax,0x1
    0x2ca610f: add    rsp,0x8
    0x2ca6113: pop    rbx
    0x2ca6114: pop    r14
    0x2ca6116: ret
    */
    xp2::unimplemented(0x2ca60d0);
}

// XP2 pending 0x2ca6120
int32_t ICityReligion::lAddOneFollower(lua_State * L) {
    /* XP2 assembly
    0x2ca6120: push   r14
    0x2ca6122: push   rbx
    0x2ca6123: push   rax
    0x2ca6124: mov    rbx,rdi
    0x2ca6127: mov    esi,0x1
    0x2ca612c: mov    edx,0x1
    0x2ca6131: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6136: mov    r14,rax
    0x2ca6139: mov    esi,0x2
    0x2ca613e: mov    rdi,rbx
    0x2ca6141: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6146: mov    rdi,r14
    0x2ca6149: mov    esi,eax
    0x2ca614b: call   1f889a0 <GameCore::City::Religion::AddOneFollower(GameCore::ReligionTypes)@plt>
    0x2ca6150: xor    eax,eax
    0x2ca6152: add    rsp,0x8
    0x2ca6156: pop    rbx
    0x2ca6157: pop    r14
    0x2ca6159: ret
    */
    xp2::unimplemented(0x2ca6120);
}

// XP2 pending 0x2ca6160
int32_t ICityReligion::lSetAllCityToReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca6160: push   r14
    0x2ca6162: push   rbx
    0x2ca6163: push   rax
    0x2ca6164: mov    rbx,rdi
    0x2ca6167: mov    esi,0x1
    0x2ca616c: mov    edx,0x1
    0x2ca6171: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6176: mov    r14,rax
    0x2ca6179: mov    esi,0x2
    0x2ca617e: mov    rdi,rbx
    0x2ca6181: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6186: mov    rdi,r14
    0x2ca6189: mov    esi,eax
    0x2ca618b: call   1e22cf0 <GameCore::City::Religion::SetAllCityToReligion(GameCore::ReligionTypes)@plt>
    0x2ca6190: xor    eax,eax
    0x2ca6192: add    rsp,0x8
    0x2ca6196: pop    rbx
    0x2ca6197: pop    r14
    0x2ca6199: ret
    */
    xp2::unimplemented(0x2ca6160);
}

// XP2 pending 0x2ca61a0
int32_t ICityReligion::lAddReligiousPressure(lua_State * L) {
    /* XP2 assembly
    0x2ca61a0: push   rbp
    0x2ca61a1: push   r15
    0x2ca61a3: push   r14
    0x2ca61a5: push   r13
    0x2ca61a7: push   r12
    0x2ca61a9: push   rbx
    0x2ca61aa: push   rax
    0x2ca61ab: mov    rbx,rdi
    0x2ca61ae: mov    esi,0x1
    0x2ca61b3: mov    edx,0x1
    0x2ca61b8: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca61bd: mov    r14,rax
    0x2ca61c0: mov    esi,0x2
    0x2ca61c5: mov    rdi,rbx
    0x2ca61c8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61cd: mov    r15d,eax
    0x2ca61d0: mov    esi,0x3
    0x2ca61d5: mov    rdi,rbx
    0x2ca61d8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61dd: mov    r12d,eax
    0x2ca61e0: mov    esi,0x4
    0x2ca61e5: mov    rdi,rbx
    0x2ca61e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61ed: mov    ebp,eax
    0x2ca61ef: mov    esi,0x5
    0x2ca61f4: mov    rdi,rbx
    0x2ca61f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61fc: mov    ebx,eax
    0x2ca61fe: mov    r13,rsp
    0x2ca6201: mov    rdi,r13
    0x2ca6204: mov    esi,ebp
    0x2ca6206: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ca620b: mov    rdi,r14
    0x2ca620e: mov    esi,r15d
    0x2ca6211: mov    edx,r12d
    0x2ca6214: mov    rcx,r13
    0x2ca6217: mov    r8d,ebx
    0x2ca621a: call   1ecf4f0 <GameCore::City::Religion::AddReligiousPressure(GameCore::City::ReligiousFollowerChangeReason, GameCore::ReligionTypes, FixedPointT<8u>, GameCore::PlayerTypes)@plt>
    0x2ca621f: xor    eax,eax
    0x2ca6221: add    rsp,0x8
    0x2ca6225: pop    rbx
    0x2ca6226: pop    r12
    0x2ca6228: pop    r13
    0x2ca622a: pop    r14
    0x2ca622c: pop    r15
    0x2ca622e: pop    rbp
    0x2ca622f: ret
    */
    xp2::unimplemented(0x2ca61a0);
}

// XP2 pending 0x2ca6230
int32_t ICityReligion::lRemoveOtherReligions(lua_State * L) {
    /* XP2 assembly
    0x2ca6230: push   rbp
    0x2ca6231: push   r15
    0x2ca6233: push   r14
    0x2ca6235: push   rbx
    0x2ca6236: push   rax
    0x2ca6237: mov    rbx,rdi
    0x2ca623a: mov    esi,0x1
    0x2ca623f: mov    edx,0x1
    0x2ca6244: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6249: mov    r14,rax
    0x2ca624c: mov    esi,0x2
    0x2ca6251: mov    rdi,rbx
    0x2ca6254: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6259: mov    r15d,eax
    0x2ca625c: mov    esi,0x3
    0x2ca6261: mov    rdi,rbx
    0x2ca6264: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6269: mov    ebp,eax
    0x2ca626b: mov    esi,0x4
    0x2ca6270: mov    rdi,rbx
    0x2ca6273: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6278: mov    rdi,r14
    0x2ca627b: mov    esi,r15d
    0x2ca627e: mov    edx,ebp
    0x2ca6280: mov    ecx,eax
    0x2ca6282: call   1f5bcb0 <GameCore::City::Religion::RemoveOtherReligions(GameCore::ReligionTypes, int, GameCore::PlayerTypes)@plt>
    0x2ca6287: xor    eax,eax
    0x2ca6289: add    rsp,0x8
    0x2ca628d: pop    rbx
    0x2ca628e: pop    r14
    0x2ca6290: pop    r15
    0x2ca6292: pop    rbp
    0x2ca6293: ret
    */
    xp2::unimplemented(0x2ca6230);
}

// XP2 pending 0x2ca62a0
int32_t ICityReligion::lRemovePressureOneReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca62a0: push   rbp
    0x2ca62a1: push   r15
    0x2ca62a3: push   r14
    0x2ca62a5: push   r12
    0x2ca62a7: push   rbx
    0x2ca62a8: sub    rsp,0x10
    0x2ca62ac: mov    rbx,rdi
    0x2ca62af: mov    esi,0x1
    0x2ca62b4: mov    edx,0x1
    0x2ca62b9: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca62be: mov    r14,rax
    0x2ca62c1: mov    esi,0x2
    0x2ca62c6: mov    rdi,rbx
    0x2ca62c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62ce: mov    r15d,eax
    0x2ca62d1: mov    esi,0x3
    0x2ca62d6: mov    rdi,rbx
    0x2ca62d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62de: mov    ebp,eax
    0x2ca62e0: mov    esi,0x4
    0x2ca62e5: mov    rdi,rbx
    0x2ca62e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62ed: mov    ebx,eax
    0x2ca62ef: lea    r12,[rsp+0x8]
    0x2ca62f4: mov    rdi,r12
    0x2ca62f7: mov    esi,ebp
    0x2ca62f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ca62fe: mov    rdi,r14
    0x2ca6301: mov    esi,r15d
    0x2ca6304: mov    rdx,r12
    0x2ca6307: mov    ecx,ebx
    0x2ca6309: call   1e063a0 <GameCore::City::Religion::RemovePressureOneReligion(GameCore::ReligionTypes, FixedPointT<8u>, GameCore::PlayerTypes)@plt>
    0x2ca630e: xor    eax,eax
    0x2ca6310: add    rsp,0x10
    0x2ca6314: pop    rbx
    0x2ca6315: pop    r12
    0x2ca6317: pop    r14
    0x2ca6319: pop    r15
    0x2ca631b: pop    rbp
    0x2ca631c: ret
    */
    xp2::unimplemented(0x2ca62a0);
}

// XP2 pending 0x2ca6340
int32_t ICityReligion::lGetMajorityReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca6340: mov    rsi,QWORD PTR [rip+0xe6cae9]        # 3b12e30 <GameCore::City::Religion::GetMajorityReligion() const+0x1b103b0>
    0x2ca6347: xor    edx,edx
    0x2ca6349: jmp    1f4d780 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::City::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca6340);
}

// XP2 pending 0x2ca6350
int32_t ICityReligion::lGetActivePantheon(lua_State * L) {
    /* XP2 assembly
    0x2ca6350: mov    rsi,QWORD PTR [rip+0xe66599]        # 3b0c8f0 <GameCore::City::Religion::GetActivePantheon() const+0x12494d0>
    0x2ca6357: xor    edx,edx
    0x2ca6359: jmp    1e63b80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::City::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca6350);
}

} // namespace GameCore::Lua
