#include "GameCore/Cache/Lua/IPlayerGovernors.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a39a0
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerGovernors>();
}

// Linux XP2 RVA 0x27a3a20
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetGovernorPoints", lGetGovernorPoints);
    GameCore::Lua::detail::setMethod(L, t, "CanAppoint", lCanAppoint);
    GameCore::Lua::detail::setMethod(L, t, "CanAppointGovernor", lCanAppointGovernor);
    GameCore::Lua::detail::setMethod(L, t, "CanEverAppointGovernor", lCanEverAppointGovernor);
    GameCore::Lua::detail::setMethod(L, t, "CanPromote", lCanPromote);
    GameCore::Lua::detail::setMethod(L, t, "GetGovernorPointsSpent", lGetGovernorPointsSpent);
    GameCore::Lua::detail::setMethod(L, t, "HasGovernor", lHasGovernor);
    GameCore::Lua::detail::setMethod(L, t, "IsGovernorEstablished", lIsGovernorEstablished);
    GameCore::Lua::detail::setMethod(L, t, "GetAssignedGovernor", lGetAssignedGovernor);
    GameCore::Lua::detail::setMethod(L, t, "GetAssignedCity", lGetAssignedCity);
    GameCore::Lua::detail::setMethod(L, t, "GetGovernor", lGetGovernor);
    GameCore::Lua::detail::setMethod(L, t, "GetGovernorList", lGetGovernorList);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToEstablish", lGetTurnsToEstablish);
    GameCore::Lua::detail::setMethod(L, t, "GetBaseTurnsUntilEstablished", lGetBaseTurnsUntilEstablished);
    GameCore::Lua::detail::setMethod(L, t, "CanAssignGovernor", lCanAssignGovernor);
    GameCore::Lua::detail::setMethod(L, t, "CanPromoteGovernor", lCanPromoteGovernor);
    GameCore::Lua::detail::setMethod(L, t, "CanEarnPromotion", lCanEarnPromotion);
    GameCore::Lua::detail::setMethod(L, t, "HasTitleBeenConsidered", lHasTitleBeenConsidered);
    GameCore::Lua::detail::setMethod(L, t, "SetTitleConsidered", lSetTitleConsidered);
    GameCore::Lua::detail::setMethod(L, t, "GetSecretSociety", lGetSecretSociety);
    GameCore::Lua::detail::setMethod(L, t, "IsAwareOfSecretSociety", lIsAwareOfSecretSociety);
}

// XP2 pending 0x27a3dd0
int32_t IPlayerGovernors::lCanAppointGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3dd0: push   r14
    0x27a3dd2: push   rbx
    0x27a3dd3: push   rax
    0x27a3dd4: mov    rbx,rdi
    0x27a3dd7: mov    esi,0x1
    0x27a3ddc: mov    edx,0x1
    0x27a3de1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3de6: mov    r14,rax
    0x27a3de9: mov    esi,0x2
    0x27a3dee: mov    rdi,rbx
    0x27a3df1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3df6: mov    rdi,rsp
    0x27a3df9: mov    esi,eax
    0x27a3dfb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3e00: mov    esi,DWORD PTR [rsp]
    0x27a3e03: mov    rdi,r14
    0x27a3e06: call   1ec79c0 <GameCore::Cache::Player::Governors::CanAppointGovernor(GameCore::HashID) const@plt>
    0x27a3e0b: movzx  esi,al
    0x27a3e0e: mov    rdi,rbx
    0x27a3e11: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3e16: mov    eax,0x1
    0x27a3e1b: add    rsp,0x8
    0x27a3e1f: pop    rbx
    0x27a3e20: pop    r14
    0x27a3e22: ret
    */
    xp2::unimplemented(0x27a3dd0);
}

// XP2 pending 0x27a3e30
int32_t IPlayerGovernors::lCanEverAppointGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3e30: push   r14
    0x27a3e32: push   rbx
    0x27a3e33: push   rax
    0x27a3e34: mov    rbx,rdi
    0x27a3e37: mov    esi,0x1
    0x27a3e3c: mov    edx,0x1
    0x27a3e41: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3e46: mov    r14,rax
    0x27a3e49: mov    esi,0x2
    0x27a3e4e: mov    rdi,rbx
    0x27a3e51: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3e56: mov    rdi,rsp
    0x27a3e59: mov    esi,eax
    0x27a3e5b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3e60: mov    esi,DWORD PTR [rsp]
    0x27a3e63: mov    rdi,r14
    0x27a3e66: call   1e9f3b0 <GameCore::Cache::Player::Governors::CanEverAppointGovernor(GameCore::HashID) const@plt>
    0x27a3e6b: movzx  esi,al
    0x27a3e6e: mov    rdi,rbx
    0x27a3e71: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3e76: mov    eax,0x1
    0x27a3e7b: add    rsp,0x8
    0x27a3e7f: pop    rbx
    0x27a3e80: pop    r14
    0x27a3e82: ret
    */
    xp2::unimplemented(0x27a3e30);
}

// XP2 pending 0x27a3e90
int32_t IPlayerGovernors::lHasGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3e90: push   r14
    0x27a3e92: push   rbx
    0x27a3e93: push   rax
    0x27a3e94: mov    rbx,rdi
    0x27a3e97: mov    esi,0x1
    0x27a3e9c: mov    edx,0x1
    0x27a3ea1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3ea6: mov    r14,rax
    0x27a3ea9: mov    esi,0x2
    0x27a3eae: mov    rdi,rbx
    0x27a3eb1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3eb6: mov    rdi,rsp
    0x27a3eb9: mov    esi,eax
    0x27a3ebb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3ec0: mov    esi,DWORD PTR [rsp]
    0x27a3ec3: mov    rdi,r14
    0x27a3ec6: call   1e68ec0 <GameCore::Cache::Player::Governors::HasGovernor(GameCore::HashID) const@plt>
    0x27a3ecb: movzx  esi,al
    0x27a3ece: mov    rdi,rbx
    0x27a3ed1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3ed6: mov    eax,0x1
    0x27a3edb: add    rsp,0x8
    0x27a3edf: pop    rbx
    0x27a3ee0: pop    r14
    0x27a3ee2: ret
    */
    xp2::unimplemented(0x27a3e90);
}

// XP2 pending 0x27a3ef0
int32_t IPlayerGovernors::lIsGovernorEstablished(lua_State * L) {
    /* XP2 assembly
    0x27a3ef0: push   rbx
    0x27a3ef1: mov    rbx,rdi
    0x27a3ef4: mov    esi,0x1
    0x27a3ef9: mov    edx,0x1
    0x27a3efe: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f03: mov    esi,0x2
    0x27a3f08: mov    edx,0x1
    0x27a3f0d: mov    rdi,rbx
    0x27a3f10: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f15: test   rax,rax
    0x27a3f18: je     27a3f27
    0x27a3f1a: mov    rdi,rax
    0x27a3f1d: call   1fb9368 <GameCore::Cache::Governor::Instance::IsEstablished() const@plt>
    0x27a3f22: movzx  esi,al
    0x27a3f25: jmp    27a3f29
    0x27a3f27: xor    esi,esi
    0x27a3f29: mov    rdi,rbx
    0x27a3f2c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3f31: mov    eax,0x1
    0x27a3f36: pop    rbx
    0x27a3f37: ret
    */
    xp2::unimplemented(0x27a3ef0);
}

// XP2 pending 0x27a3f40
int32_t IPlayerGovernors::lGetAssignedGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3f40: push   r14
    0x27a3f42: push   rbx
    0x27a3f43: push   rax
    0x27a3f44: mov    rbx,rdi
    0x27a3f47: mov    esi,0x1
    0x27a3f4c: mov    edx,0x1
    0x27a3f51: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f56: mov    r14,rax
    0x27a3f59: mov    esi,0x2
    0x27a3f5e: mov    edx,0x1
    0x27a3f63: mov    rdi,rbx
    0x27a3f66: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f6b: test   rax,rax
    0x27a3f6e: je     27a3f80
    0x27a3f70: mov    rdi,r14
    0x27a3f73: mov    rsi,rax
    0x27a3f76: call   1f68910 <GameCore::Cache::Player::Governors::GetAssignedGovernor(GameCore::Cache::City::Instance*) const@plt>
    0x27a3f7b: mov    rsi,rax
    0x27a3f7e: jmp    27a3f82
    0x27a3f80: xor    esi,esi
    0x27a3f82: mov    rdi,rbx
    0x27a3f85: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a3f8a: mov    eax,0x1
    0x27a3f8f: add    rsp,0x8
    0x27a3f93: pop    rbx
    0x27a3f94: pop    r14
    0x27a3f96: ret
    */
    xp2::unimplemented(0x27a3f40);
}

// XP2 pending 0x27a3fa0
int32_t IPlayerGovernors::lGetAssignedCity(lua_State * L) {
    /* XP2 assembly
    0x27a3fa0: push   r14
    0x27a3fa2: push   rbx
    0x27a3fa3: push   rax
    0x27a3fa4: mov    rbx,rdi
    0x27a3fa7: mov    esi,0x1
    0x27a3fac: mov    edx,0x1
    0x27a3fb1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3fb6: mov    r14,rax
    0x27a3fb9: mov    esi,0x2
    0x27a3fbe: mov    edx,0x1
    0x27a3fc3: mov    rdi,rbx
    0x27a3fc6: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3fcb: test   rax,rax
    0x27a3fce: je     27a3fe0
    0x27a3fd0: mov    rdi,r14
    0x27a3fd3: mov    rsi,rax
    0x27a3fd6: call   1ef7ad0 <GameCore::Cache::Player::Governors::GetAssignedCity(GameCore::Cache::Governor::Instance*) const@plt>
    0x27a3fdb: mov    rsi,rax
    0x27a3fde: jmp    27a3fe2
    0x27a3fe0: xor    esi,esi
    0x27a3fe2: mov    rdi,rbx
    0x27a3fe5: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x27a3fea: mov    eax,0x1
    0x27a3fef: add    rsp,0x8
    0x27a3ff3: pop    rbx
    0x27a3ff4: pop    r14
    0x27a3ff6: ret
    */
    xp2::unimplemented(0x27a3fa0);
}

// XP2 pending 0x27a4000
int32_t IPlayerGovernors::lGetGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a4000: push   r14
    0x27a4002: push   rbx
    0x27a4003: push   rax
    0x27a4004: mov    rbx,rdi
    0x27a4007: mov    esi,0x1
    0x27a400c: mov    edx,0x1
    0x27a4011: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4016: mov    r14,rax
    0x27a4019: mov    esi,0x2
    0x27a401e: mov    rdi,rbx
    0x27a4021: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4026: mov    rdi,rsp
    0x27a4029: mov    esi,eax
    0x27a402b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4030: mov    esi,DWORD PTR [rsp]
    0x27a4033: mov    rdi,r14
    0x27a4036: call   1faeee0 <GameCore::Cache::Player::Governors::GetGovernor(GameCore::HashID) const@plt>
    0x27a403b: mov    rdi,rbx
    0x27a403e: mov    rsi,rax
    0x27a4041: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a4046: mov    eax,0x1
    0x27a404b: add    rsp,0x8
    0x27a404f: pop    rbx
    0x27a4050: pop    r14
    0x27a4052: ret
    */
    xp2::unimplemented(0x27a4000);
}

// XP2 pending 0x27a4060
int32_t IPlayerGovernors::lGetGovernorList(lua_State * L) {
    /* XP2 assembly
    0x27a4060: push   rbp
    0x27a4061: push   r15
    0x27a4063: push   r14
    0x27a4065: push   rbx
    0x27a4066: sub    rsp,0x28
    0x27a406a: mov    r14,rdi
    0x27a406d: mov    esi,0x1
    0x27a4072: mov    edx,0x1
    0x27a4077: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a407c: mov    rbx,rax
    0x27a407f: lea    rbp,[rsp+0x8]
    0x27a4084: mov    rdi,rbp
    0x27a4087: call   1f90440 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::vector()@plt>
    0x27a408c: mov    rdi,rbx
    0x27a408f: mov    rsi,rbp
    0x27a4092: call   1f966d0 <GameCore::Cache::Player::Governors::GetGovernorList(eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>*) const@plt>
    0x27a4097: movzx  esi,al
    0x27a409a: mov    rdi,r14
    0x27a409d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a40a2: lea    rdi,[rsp+0x8]
    0x27a40a7: call   1e293c0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::size() const@plt>
    0x27a40ac: xor    edx,edx
    0x27a40ae: mov    rdi,r14
    0x27a40b1: mov    esi,eax
    0x27a40b3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a40b8: lea    rbp,[rsp+0x8]
    0x27a40bd: mov    rdi,rbp
    0x27a40c0: call   1f48ee0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::begin()@plt>
    0x27a40c5: mov    rbx,rax
    0x27a40c8: mov    rdi,rbp
    0x27a40cb: call   1f792a0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::end()@plt>
    0x27a40d0: cmp    rbx,rax
    0x27a40d3: je     27a410e
    0x27a40d5: mov    ebp,0x1
    0x27a40da: lea    r15,[rsp+0x8]
    0x27a40df: nop
    0x27a40e0: mov    rsi,QWORD PTR [rbx]
    0x27a40e3: mov    rdi,r14
    0x27a40e6: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a40eb: mov    esi,0xfffffffe
    0x27a40f0: mov    rdi,r14
    0x27a40f3: mov    edx,ebp
    0x27a40f5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a40fa: add    ebp,0x1
    0x27a40fd: add    rbx,0x8
    0x27a4101: mov    rdi,r15
    0x27a4104: call   1f792a0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::end()@plt>
    0x27a4109: cmp    rbx,rax
    0x27a410c: jne    27a40e0
    0x27a410e: lea    rdi,[rsp+0x8]
    0x27a4113: call   1e47680 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::~vector()@plt>
    0x27a4118: mov    eax,0x2
    0x27a411d: add    rsp,0x28
    0x27a4121: pop    rbx
    0x27a4122: pop    r14
    0x27a4124: pop    r15
    0x27a4126: pop    rbp
    0x27a4127: ret
    0x27a4128: jmp    27a412a
    0x27a412a: mov    rbx,rax
    0x27a412d: lea    rdi,[rsp+0x8]
    0x27a4132: call   1e47680 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::~vector()@plt>
    0x27a4137: mov    rdi,rbx
    0x27a413a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a4060);
}

// XP2 pending 0x27a4140
int32_t IPlayerGovernors::lGetTurnsToEstablish(lua_State * L) {
    /* XP2 assembly
    0x27a4140: push   r14
    0x27a4142: push   rbx
    0x27a4143: push   rax
    0x27a4144: mov    rbx,rdi
    0x27a4147: mov    esi,0x1
    0x27a414c: mov    edx,0x1
    0x27a4151: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4156: mov    r14,rax
    0x27a4159: mov    esi,0x2
    0x27a415e: mov    rdi,rbx
    0x27a4161: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4166: test   eax,eax
    0x27a4168: je     27a4183
    0x27a416a: mov    rdi,rsp
    0x27a416d: mov    esi,eax
    0x27a416f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4174: mov    esi,DWORD PTR [rsp]
    0x27a4177: mov    rdi,r14
    0x27a417a: call   1e1c0c0 <GameCore::Cache::Player::Governors::GetTurnsToEstablish(GameCore::HashID) const@plt>
    0x27a417f: mov    esi,eax
    0x27a4181: jmp    27a4188
    0x27a4183: mov    esi,0xffffffff
    0x27a4188: mov    rdi,rbx
    0x27a418b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a4190: mov    eax,0x1
    0x27a4195: add    rsp,0x8
    0x27a4199: pop    rbx
    0x27a419a: pop    r14
    0x27a419c: ret
    */
    xp2::unimplemented(0x27a4140);
}

// XP2 pending 0x27a41a0
int32_t IPlayerGovernors::lCanAssignGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a41a0: push   rbp
    0x27a41a1: push   r15
    0x27a41a3: push   r14
    0x27a41a5: push   r13
    0x27a41a7: push   r12
    0x27a41a9: push   rbx
    0x27a41aa: sub    rsp,0x68
    0x27a41ae: mov    rbx,rdi
    0x27a41b1: mov    ebp,0x1
    0x27a41b6: mov    esi,0x1
    0x27a41bb: mov    edx,0x1
    0x27a41c0: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a41c5: mov    r14,rax
    0x27a41c8: mov    rdi,rbx
    0x27a41cb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a41d0: cmp    eax,0x3
    0x27a41d3: jl     27a4296
    0x27a41d9: cmp    eax,0x3
    0x27a41dc: je     27a4201
    0x27a41de: mov    esi,0x4
    0x27a41e3: mov    rdi,rbx
    0x27a41e6: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27a41eb: test   eax,eax
    0x27a41ed: je     27a4201
    0x27a41ef: mov    esi,0x4
    0x27a41f4: mov    rdi,rbx
    0x27a41f7: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a41fc: mov    r12d,eax
    0x27a41ff: jmp    27a4204
    0x27a4201: xor    r12d,r12d
    0x27a4204: mov    esi,0x2
    0x27a4209: mov    rdi,rbx
    0x27a420c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4211: mov    r13d,eax
    0x27a4214: mov    esi,0x3
    0x27a4219: mov    edx,0x1
    0x27a421e: mov    rdi,rbx
    0x27a4221: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4226: mov    r15,rax
    0x27a4229: test   r15,r15
    0x27a422c: je     27a4296
    0x27a422e: test   r12b,r12b
    0x27a4231: je     27a42b1
    0x27a4233: lea    rbp,[rsp+0x10]
    0x27a4238: mov    rdi,rbp
    0x27a423b: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27a4240: lea    rdi,[rsp+0x8]
    0x27a4245: mov    esi,r13d
    0x27a4248: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a424d: mov    esi,DWORD PTR [rsp+0x8]
    0x27a4251: mov    rdi,r14
    0x27a4254: mov    rdx,r15
    0x27a4257: mov    rcx,rbp
    0x27a425a: call   1e91b20 <GameCore::Cache::Player::Governors::CanAssignGovernor(GameCore::HashID, GameCore::Cache::City::Instance*, Data::TypedVariantMap*) const@plt>
    0x27a425f: movzx  esi,al
    0x27a4262: mov    rdi,rbx
    0x27a4265: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a426a: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27a426f: mov    rbp,QWORD PTR [rax]
    0x27a4272: lea    rdx,[rsp+0x10]
    0x27a4277: xor    ecx,ecx
    0x27a4279: mov    rdi,rax
    0x27a427c: mov    rsi,rbx
    0x27a427f: call   QWORD PTR [rbp+0xb0]
    0x27a4285: lea    rdi,[rsp+0x10]
    0x27a428a: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a428f: mov    ebp,0x2
    0x27a4294: jmp    27a42a0
    0x27a4296: xor    esi,esi
    0x27a4298: mov    rdi,rbx
    0x27a429b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a42a0: mov    eax,ebp
    0x27a42a2: add    rsp,0x68
    0x27a42a6: pop    rbx
    0x27a42a7: pop    r12
    0x27a42a9: pop    r13
    0x27a42ab: pop    r14
    0x27a42ad: pop    r15
    0x27a42af: pop    rbp
    0x27a42b0: ret
    0x27a42b1: mov    rdi,rsp
    0x27a42b4: mov    esi,r13d
    0x27a42b7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a42bc: mov    esi,DWORD PTR [rsp]
    0x27a42bf: xor    ecx,ecx
    0x27a42c1: mov    rdi,r14
    0x27a42c4: mov    rdx,r15
    0x27a42c7: call   1e91b20 <GameCore::Cache::Player::Governors::CanAssignGovernor(GameCore::HashID, GameCore::Cache::City::Instance*, Data::TypedVariantMap*) const@plt>
    0x27a42cc: movzx  esi,al
    0x27a42cf: mov    rdi,rbx
    0x27a42d2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a42d7: mov    ebp,0x1
    0x27a42dc: jmp    27a42a0
    0x27a42de: mov    rbx,rax
    0x27a42e1: lea    rdi,[rsp+0x10]
    0x27a42e6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a42eb: mov    rdi,rbx
    0x27a42ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a41a0);
}

// XP2 pending 0x27a4300
int32_t IPlayerGovernors::lCanPromoteGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a4300: push   r14
    0x27a4302: push   rbx
    0x27a4303: push   rax
    0x27a4304: mov    rbx,rdi
    0x27a4307: mov    esi,0x1
    0x27a430c: mov    edx,0x1
    0x27a4311: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4316: mov    r14,rax
    0x27a4319: mov    esi,0x2
    0x27a431e: mov    rdi,rbx
    0x27a4321: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4326: mov    rdi,rsp
    0x27a4329: mov    esi,eax
    0x27a432b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4330: mov    esi,DWORD PTR [rsp]
    0x27a4333: mov    rdi,r14
    0x27a4336: call   1f06070 <GameCore::Cache::Player::Governors::CanPromoteGovernor(GameCore::HashID) const@plt>
    0x27a433b: movzx  esi,al
    0x27a433e: mov    rdi,rbx
    0x27a4341: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a4346: mov    eax,0x1
    0x27a434b: add    rsp,0x8
    0x27a434f: pop    rbx
    0x27a4350: pop    r14
    0x27a4352: ret
    */
    xp2::unimplemented(0x27a4300);
}

// XP2 pending 0x27a4360
int32_t IPlayerGovernors::lCanEarnPromotion(lua_State * L) {
    /* XP2 assembly
    0x27a4360: push   rbp
    0x27a4361: push   r15
    0x27a4363: push   r14
    0x27a4365: push   r12
    0x27a4367: push   rbx
    0x27a4368: sub    rsp,0x20
    0x27a436c: mov    rbx,rdi
    0x27a436f: mov    esi,0x1
    0x27a4374: mov    edx,0x1
    0x27a4379: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a437e: mov    r14,rax
    0x27a4381: mov    esi,0x2
    0x27a4386: mov    rdi,rbx
    0x27a4389: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a438e: mov    r12d,eax
    0x27a4391: lea    rdi,[rsp+0x18]
    0x27a4396: mov    esi,r12d
    0x27a4399: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a439e: mov    esi,DWORD PTR [rsp+0x18]
    0x27a43a2: mov    rdi,r14
    0x27a43a5: call   1faeee0 <GameCore::Cache::Player::Governors::GetGovernor(GameCore::HashID) const@plt>
    0x27a43aa: mov    rbp,rax
    0x27a43ad: mov    esi,0x3
    0x27a43b2: mov    rdi,rbx
    0x27a43b5: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a43ba: mov    r15d,eax
    0x27a43bd: test   rbp,rbp
    0x27a43c0: je     27a43f1
    0x27a43c2: lea    rdi,[rsp+0x10]
    0x27a43c7: mov    esi,r12d
    0x27a43ca: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a43cf: lea    rdi,[rsp+0x8]
    0x27a43d4: mov    esi,r15d
    0x27a43d7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a43dc: mov    esi,DWORD PTR [rsp+0x10]
    0x27a43e0: mov    edx,DWORD PTR [rsp+0x8]
    0x27a43e4: mov    rdi,r14
    0x27a43e7: call   1f91360 <GameCore::Cache::Player::Governors::CanEarnPromotion(GameCore::HashID, GameCore::HashID) const@plt>
    0x27a43ec: movzx  esi,al
    0x27a43ef: jmp    27a43f3
    0x27a43f1: xor    esi,esi
    0x27a43f3: mov    rdi,rbx
    0x27a43f6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a43fb: mov    eax,0x1
    0x27a4400: add    rsp,0x20
    0x27a4404: pop    rbx
    0x27a4405: pop    r12
    0x27a4407: pop    r14
    0x27a4409: pop    r15
    0x27a440b: pop    rbp
    0x27a440c: ret
    */
    xp2::unimplemented(0x27a4360);
}

// Linux XP2 RVA 0x27a4410
IPlayerGovernors::IPlayerGovernors() = default;

// XP2 pending 0x27a4430
int32_t IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x27a4430: mov    rsi,QWORD PTR [rip+0x1362151]        # 3b06588 <GameCore::Cache::Player::Governors::GetGovernorPoints() const+0x1361ca8>
    0x27a4437: xor    edx,edx
    0x27a4439: jmp    1e8e0c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4430);
}

// XP2 pending 0x27a4440
int32_t IPlayerGovernors::lCanAppoint(lua_State * L) {
    /* XP2 assembly
    0x27a4440: mov    rsi,QWORD PTR [rip+0x137bf31]        # 3b20378 <GameCore::Cache::Player::Governors::CanAppoint() const+0x137ba38>
    0x27a4447: xor    edx,edx
    0x27a4449: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4440);
}

// XP2 pending 0x27a4450
int32_t IPlayerGovernors::lCanPromote(lua_State * L) {
    /* XP2 assembly
    0x27a4450: mov    rsi,QWORD PTR [rip+0x1378c99]        # 3b1d0f0 <GameCore::Cache::Player::Governors::CanPromote() const+0x13787a0>
    0x27a4457: xor    edx,edx
    0x27a4459: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4450);
}

// XP2 pending 0x27a4460
int32_t IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    /* XP2 assembly
    0x27a4460: mov    rsi,QWORD PTR [rip+0x1372069]        # 3b164d0 <GameCore::Cache::Player::Governors::GetGovernorPointsSpent() const+0x1371b70>
    0x27a4467: xor    edx,edx
    0x27a4469: jmp    1e8e0c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4460);
}

// XP2 pending 0x27a4470
int32_t IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State * L) {
    /* XP2 assembly
    0x27a4470: mov    rsi,QWORD PTR [rip+0x13748b9]        # 3b18d30 <GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished() const+0x1374370>
    0x27a4477: xor    edx,edx
    0x27a4479: jmp    1f34450 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4470);
}

// XP2 pending 0x27a4480
int32_t IPlayerGovernors::lHasTitleBeenConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a4480: mov    rsi,QWORD PTR [rip+0x13706a9]        # 3b14b30 <GameCore::Cache::Player::Governors::HasTitleBeenConsidered() const+0x133cc30>
    0x27a4487: xor    edx,edx
    0x27a4489: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a4480);
}

// XP2 pending 0x27a4490
int32_t IPlayerGovernors::lSetTitleConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a4490: mov    rsi,QWORD PTR [rip+0x136f6a9]        # 3b13b40 <GameCore::Cache::Player::Governors::SetTitleConsidered(bool)+0x133bc20>
    0x27a4497: xor    edx,edx
    0x27a4499: jmp    1e0f090 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Governors::*)(bool))@plt>
    */
    xp2::unimplemented(0x27a4490);
}

// XP2 pending 0x27a44a0
int32_t IPlayerGovernors::lGetSecretSociety(lua_State * L) {
    /* XP2 assembly
    0x27a44a0: mov    rsi,QWORD PTR [rip+0x1371879]        # 3b15d20 <GameCore::Cache::Player::Governors::GetSecretSociety() const+0x133dde0>
    0x27a44a7: xor    edx,edx
    0x27a44a9: jmp    1e764b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<GameCore::HashID>(lua_State*, GameCore::HashID (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x27a44a0);
}

// XP2 pending 0x27a44b0
int32_t IPlayerGovernors::lIsAwareOfSecretSociety(lua_State * L) {
    /* XP2 assembly
    0x27a44b0: mov    rsi,QWORD PTR [rip+0x1372639]        # 3b16af0 <GameCore::Cache::Player::Governors::IsAwareOfSecretSociety(GameCore::HashID) const+0x133eb40>
    0x27a44b7: xor    edx,edx
    0x27a44b9: jmp    1e91050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool, GameCore::HashID>(lua_State*, bool (GameCore::Cache::Player::Governors::*)(GameCore::HashID) const)@plt>
    */
    xp2::unimplemented(0x27a44b0);
}

// Linux XP2 RVA 0x27a3a10
void IPlayerGovernors::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4b50
const char* IPlayerGovernors::GetTypeName() { return "CachePlayerGovernors"; }

} // namespace GameCore::Cache::Lua
