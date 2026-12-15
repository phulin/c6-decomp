#include "GameCore/Lua/IPlayerDistricts.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd97a0
void IPlayerDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDistricts>();
}

// Linux XP2 RVA 0x2cd9820
void IPlayerDistricts::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
}

// XP2 pending 0x2cd98d0
int32_t IPlayerDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cd98d0: push   rbp
    0x2cd98d1: push   r14
    0x2cd98d3: push   rbx
    0x2cd98d4: sub    rsp,0x10
    0x2cd98d8: mov    r14,rdi
    0x2cd98db: mov    esi,0x1
    0x2cd98e0: mov    edx,0x1
    0x2cd98e5: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd98ea: mov    rbx,rax
    0x2cd98ed: mov    esi,0x2
    0x2cd98f2: mov    rdi,r14
    0x2cd98f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd98fa: mov    ebp,eax
    0x2cd98fc: mov    DWORD PTR [rsp+0xc],ebp
    0x2cd9900: mov    rdi,rbx
    0x2cd9903: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x2cd9908: lea    rsi,[rsp+0xc]
    0x2cd990d: mov    rdi,rax
    0x2cd9910: test   ebp,ebp
    0x2cd9912: je     2cd991b
    0x2cd9914: call   1efa3e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x2cd9919: jmp    2cd9920
    0x2cd991b: call   1e7f680 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x2cd9920: mov    rbx,rax
    0x2cd9923: test   rbx,rbx
    0x2cd9926: je     2cd9946
    0x2cd9928: mov    esi,DWORD PTR [rsp+0xc]
    0x2cd992c: mov    rdi,r14
    0x2cd992f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd9934: mov    rdi,r14
    0x2cd9937: mov    rsi,rbx
    0x2cd993a: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2cd993f: mov    eax,0x2
    0x2cd9944: jmp    2cd9948
    0x2cd9946: xor    eax,eax
    0x2cd9948: add    rsp,0x10
    0x2cd994c: pop    rbx
    0x2cd994d: pop    r14
    0x2cd994f: pop    rbp
    0x2cd9950: ret
    */
    xp2::unimplemented(0x2cd98d0);
}

// XP2 pending 0x2cd9960
int32_t IPlayerDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cd9960: push   rbx
    0x2cd9961: mov    rbx,rdi
    0x2cd9964: mov    esi,0xffffd8ed
    0x2cd9969: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd996e: mov    esi,0x1
    0x2cd9973: mov    rdi,rbx
    0x2cd9976: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd997b: xor    esi,esi
    0x2cd997d: mov    rdi,rbx
    0x2cd9980: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd9985: mov    eax,0x3
    0x2cd998a: pop    rbx
    0x2cd998b: ret
    */
    xp2::unimplemented(0x2cd9960);
}

// XP2 pending 0x2cd9990
int32_t IPlayerDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cd9990: push   rbx
    0x2cd9991: mov    rbx,rdi
    0x2cd9994: mov    esi,0x1
    0x2cd9999: mov    edx,0x1
    0x2cd999e: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd99a3: mov    rdi,rax
    0x2cd99a6: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x2cd99ab: mov    rdi,rax
    0x2cd99ae: call   1f562d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Size() const@plt>
    0x2cd99b3: mov    rdi,rbx
    0x2cd99b6: mov    esi,eax
    0x2cd99b8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd99bd: mov    eax,0x1
    0x2cd99c2: pop    rbx
    0x2cd99c3: ret
    */
    xp2::unimplemented(0x2cd9990);
}

// XP2 pending 0x2cd99d0
int32_t IPlayerDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x2cd99d0: push   r14
    0x2cd99d2: push   rbx
    0x2cd99d3: push   rax
    0x2cd99d4: mov    rbx,rdi
    0x2cd99d7: mov    esi,0x1
    0x2cd99dc: mov    edx,0x1
    0x2cd99e1: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd99e6: mov    r14,rax
    0x2cd99e9: mov    esi,0x2
    0x2cd99ee: mov    rdi,rbx
    0x2cd99f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd99f6: mov    rdi,r14
    0x2cd99f9: mov    esi,eax
    0x2cd99fb: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2cd9a00: mov    rdi,rbx
    0x2cd9a03: mov    rsi,rax
    0x2cd9a06: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2cd9a0b: mov    eax,0x1
    0x2cd9a10: add    rsp,0x8
    0x2cd9a14: pop    rbx
    0x2cd9a15: pop    r14
    0x2cd9a17: ret
    */
    xp2::unimplemented(0x2cd99d0);
}

// Linux XP2 RVA 0x2cd9a20
IPlayerDistricts::IPlayerDistricts() = default;

// Linux XP2 RVA 0x2cd6200
const char* IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }

// Linux XP2 RVA 0x2cd9810
void IPlayerDistricts::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
