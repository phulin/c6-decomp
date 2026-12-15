#include "GameCore/Cache/Lua/IPlayerDistricts.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3520
void IPlayerDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDistricts>();
}

// Linux XP2 RVA 0x27a35a0
void IPlayerDistricts::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
}

// XP2 pending 0x27a3650
int32_t IPlayerDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x27a3650: push   rbp
    0x27a3651: push   r14
    0x27a3653: push   rbx
    0x27a3654: sub    rsp,0x10
    0x27a3658: mov    r14,rdi
    0x27a365b: mov    esi,0x1
    0x27a3660: mov    edx,0x1
    0x27a3665: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a366a: mov    rbx,rax
    0x27a366d: mov    esi,0x2
    0x27a3672: mov    rdi,r14
    0x27a3675: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a367a: mov    ebp,eax
    0x27a367c: mov    DWORD PTR [rsp+0xc],ebp
    0x27a3680: mov    rdi,rbx
    0x27a3683: call   1f8c320 <GameCore::Cache::Player::Districts::GetList() const@plt>
    0x27a3688: lea    rsi,[rsp+0xc]
    0x27a368d: mov    rdi,rax
    0x27a3690: test   ebp,ebp
    0x27a3692: je     27a369b
    0x27a3694: call   1ee2100 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x27a3699: jmp    27a36a0
    0x27a369b: call   1f75760 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x27a36a0: mov    rbx,rax
    0x27a36a3: test   rbx,rbx
    0x27a36a6: je     27a36c6
    0x27a36a8: mov    esi,DWORD PTR [rsp+0xc]
    0x27a36ac: mov    rdi,r14
    0x27a36af: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a36b4: mov    rdi,r14
    0x27a36b7: mov    rsi,rbx
    0x27a36ba: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x27a36bf: mov    eax,0x2
    0x27a36c4: jmp    27a36c8
    0x27a36c6: xor    eax,eax
    0x27a36c8: add    rsp,0x10
    0x27a36cc: pop    rbx
    0x27a36cd: pop    r14
    0x27a36cf: pop    rbp
    0x27a36d0: ret
    */
    xp2::unimplemented(0x27a3650);
}

// XP2 pending 0x27a36e0
int32_t IPlayerDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x27a36e0: push   rbx
    0x27a36e1: mov    rbx,rdi
    0x27a36e4: mov    esi,0xffffd8ed
    0x27a36e9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a36ee: mov    esi,0x1
    0x27a36f3: mov    rdi,rbx
    0x27a36f6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a36fb: xor    esi,esi
    0x27a36fd: mov    rdi,rbx
    0x27a3700: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a3705: mov    eax,0x3
    0x27a370a: pop    rbx
    0x27a370b: ret
    */
    xp2::unimplemented(0x27a36e0);
}

// XP2 pending 0x27a3710
int32_t IPlayerDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x27a3710: push   rbx
    0x27a3711: mov    rbx,rdi
    0x27a3714: mov    esi,0x1
    0x27a3719: mov    edx,0x1
    0x27a371e: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3723: mov    rdi,rax
    0x27a3726: call   1f8c320 <GameCore::Cache::Player::Districts::GetList() const@plt>
    0x27a372b: mov    rdi,rax
    0x27a372e: call   1eedab0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Size() const@plt>
    0x27a3733: mov    rdi,rbx
    0x27a3736: mov    esi,eax
    0x27a3738: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a373d: mov    eax,0x1
    0x27a3742: pop    rbx
    0x27a3743: ret
    */
    xp2::unimplemented(0x27a3710);
}

// XP2 pending 0x27a3750
int32_t IPlayerDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x27a3750: push   r14
    0x27a3752: push   rbx
    0x27a3753: push   rax
    0x27a3754: mov    rbx,rdi
    0x27a3757: mov    esi,0x1
    0x27a375c: mov    edx,0x1
    0x27a3761: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3766: mov    r14,rax
    0x27a3769: mov    esi,0x2
    0x27a376e: mov    rdi,rbx
    0x27a3771: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a3776: mov    rdi,r14
    0x27a3779: mov    esi,eax
    0x27a377b: call   1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x27a3780: mov    rdi,rbx
    0x27a3783: mov    rsi,rax
    0x27a3786: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x27a378b: mov    eax,0x1
    0x27a3790: add    rsp,0x8
    0x27a3794: pop    rbx
    0x27a3795: pop    r14
    0x27a3797: ret
    */
    xp2::unimplemented(0x27a3750);
}

// Linux XP2 RVA 0x27a37a0
IPlayerDistricts::IPlayerDistricts() = default;

// Linux XP2 RVA 0x279e990
const char* IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }

// Linux XP2 RVA 0x27a3590
void IPlayerDistricts::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
