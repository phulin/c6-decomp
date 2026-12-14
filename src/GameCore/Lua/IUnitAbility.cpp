#include "GameCore/Lua/IUnitAbility.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3a10
void IUnitAbility::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CanHaveAbility", lCanHaveAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetAbilities", lGetAbilities);
    GameCore::Lua::detail::setMethod(L, t, "AddAbilityCount", lAddAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "RemoveAbilityCount", lRemoveAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "ChangeAbilityCount", lChangeAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "HasAbility", lHasAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetAbilityCount", lGetAbilityCount);
}

// XP2 pending 0x2ce3b50
int32_t IUnitAbility::lCanHaveAbility(lua_State * L) {
    /* XP2 assembly
    0x2ce3b50: push   rbp
    0x2ce3b51: push   r14
    0x2ce3b53: push   rbx
    0x2ce3b54: mov    rbx,rdi
    0x2ce3b57: mov    esi,0x1
    0x2ce3b5c: mov    edx,0x1
    0x2ce3b61: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3b66: mov    r14,rax
    0x2ce3b69: xor    ebp,ebp
    0x2ce3b6b: test   r14,r14
    0x2ce3b6e: je     2ce3ba4
    0x2ce3b70: mov    rdi,rbx
    0x2ce3b73: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3b78: cmp    eax,0x2
    0x2ce3b7b: jl     2ce3ba4
    0x2ce3b7d: mov    esi,0x2
    0x2ce3b82: mov    rdi,rbx
    0x2ce3b85: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3b8a: mov    rdi,r14
    0x2ce3b8d: mov    esi,eax
    0x2ce3b8f: call   1f4a810 <GameCore::Unit::Instance::CanHaveAbility(GameCore::UnitAbilityTypes) const@plt>
    0x2ce3b94: movzx  esi,al
    0x2ce3b97: mov    rdi,rbx
    0x2ce3b9a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce3b9f: mov    ebp,0x1
    0x2ce3ba4: mov    eax,ebp
    0x2ce3ba6: pop    rbx
    0x2ce3ba7: pop    r14
    0x2ce3ba9: pop    rbp
    0x2ce3baa: ret
    */
    xp2::unimplemented(0x2ce3b50);
}

// XP2 pending 0x2ce3bb0
int32_t IUnitAbility::lGetAbilities(lua_State * L) {
    /* XP2 assembly
    0x2ce3bb0: push   rbp
    0x2ce3bb1: push   r15
    0x2ce3bb3: push   r14
    0x2ce3bb5: push   r13
    0x2ce3bb7: push   r12
    0x2ce3bb9: push   rbx
    0x2ce3bba: sub    rsp,0x18
    0x2ce3bbe: mov    r15,rdi
    0x2ce3bc1: mov    esi,0x1
    0x2ce3bc6: mov    edx,0x1
    0x2ce3bcb: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3bd0: mov    r14,rax
    0x2ce3bd3: mov    rbx,rsp
    0x2ce3bd6: mov    rdi,rbx
    0x2ce3bd9: mov    rsi,r14
    0x2ce3bdc: call   1e17920 <GameCore::Unit::Instance::GetAbilities() const@plt>
    0x2ce3be1: mov    rdi,rbx
    0x2ce3be4: call   1e730c0 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ce3be9: xor    edx,edx
    0x2ce3beb: mov    rdi,r15
    0x2ce3bee: mov    esi,eax
    0x2ce3bf0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3bf5: mov    rdi,rsp
    0x2ce3bf8: call   1e730c0 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ce3bfd: test   eax,eax
    0x2ce3bff: je     2ce3ca1
    0x2ce3c05: xor    ebx,ebx
    0x2ce3c07: mov    r12,rsp
    0x2ce3c0a: lea    r13,[rip+0x220dd9]        # 2f049ea <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4aa>
    0x2ce3c11: lea    rbp,[rip+0x27e591]        # 2f621a9 <Serialization::CurrentVersion+0x265>
    0x2ce3c18: xor    esi,esi
    0x2ce3c1a: mov    edx,0x2
    0x2ce3c1f: mov    rdi,r15
    0x2ce3c22: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3c27: mov    rdi,r12
    0x2ce3c2a: mov    rsi,rbx
    0x2ce3c2d: call   1e02510 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2ce3c32: mov    esi,DWORD PTR [rax]
    0x2ce3c34: mov    rdi,r15
    0x2ce3c37: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce3c3c: mov    esi,0xfffffffe
    0x2ce3c41: mov    rdi,r15
    0x2ce3c44: mov    rdx,r13
    0x2ce3c47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce3c4c: mov    rdi,r12
    0x2ce3c4f: mov    rsi,rbx
    0x2ce3c52: call   1e02510 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2ce3c57: mov    esi,DWORD PTR [rax]
    0x2ce3c59: mov    rdi,r14
    0x2ce3c5c: call   1f1bc50 <GameCore::Unit::Instance::GetAbilityCount(GameCore::UnitAbilityTypes) const@plt>
    0x2ce3c61: mov    rdi,r15
    0x2ce3c64: mov    esi,eax
    0x2ce3c66: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce3c6b: mov    esi,0xfffffffe
    0x2ce3c70: mov    rdi,r15
    0x2ce3c73: mov    rdx,rbp
    0x2ce3c76: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce3c7b: add    rbx,0x1
    0x2ce3c7f: mov    esi,0xfffffffe
    0x2ce3c84: mov    rdi,r15
    0x2ce3c87: mov    edx,ebx
    0x2ce3c89: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce3c8e: mov    rdi,r12
    0x2ce3c91: call   1e730c0 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ce3c96: mov    eax,eax
    0x2ce3c98: cmp    rbx,rax
    0x2ce3c9b: jb     2ce3c18
    0x2ce3ca1: mov    rdi,rsp
    0x2ce3ca4: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ce3ca9: mov    eax,0x1
    0x2ce3cae: add    rsp,0x18
    0x2ce3cb2: pop    rbx
    0x2ce3cb3: pop    r12
    0x2ce3cb5: pop    r13
    0x2ce3cb7: pop    r14
    0x2ce3cb9: pop    r15
    0x2ce3cbb: pop    rbp
    0x2ce3cbc: ret
    0x2ce3cbd: jmp    2ce3cbf
    0x2ce3cbf: mov    rbx,rax
    0x2ce3cc2: mov    rdi,rsp
    0x2ce3cc5: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ce3cca: mov    rdi,rbx
    0x2ce3ccd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ce3bb0);
}

// XP2 pending 0x2ce3ce0
int32_t IUnitAbility::lAddAbilityCount(lua_State * L) {
    /* XP2 assembly
    0x2ce3ce0: push   r14
    0x2ce3ce2: push   rbx
    0x2ce3ce3: push   rax
    0x2ce3ce4: mov    rbx,rdi
    0x2ce3ce7: mov    esi,0x1
    0x2ce3cec: mov    edx,0x1
    0x2ce3cf1: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3cf6: mov    r14,rax
    0x2ce3cf9: test   r14,r14
    0x2ce3cfc: je     2ce3d22
    0x2ce3cfe: mov    rdi,rbx
    0x2ce3d01: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3d06: cmp    eax,0x2
    0x2ce3d09: jl     2ce3d22
    0x2ce3d0b: mov    esi,0x2
    0x2ce3d10: mov    rdi,rbx
    0x2ce3d13: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3d18: mov    rdi,r14
    0x2ce3d1b: mov    esi,eax
    0x2ce3d1d: call   1f6c870 <GameCore::Unit::Instance::AddAbilityCount(GameCore::UnitAbilityTypes)@plt>
    0x2ce3d22: xor    eax,eax
    0x2ce3d24: add    rsp,0x8
    0x2ce3d28: pop    rbx
    0x2ce3d29: pop    r14
    0x2ce3d2b: ret
    */
    xp2::unimplemented(0x2ce3ce0);
}

// XP2 pending 0x2ce3d30
int32_t IUnitAbility::lRemoveAbilityCount(lua_State * L) {
    /* XP2 assembly
    0x2ce3d30: push   r14
    0x2ce3d32: push   rbx
    0x2ce3d33: push   rax
    0x2ce3d34: mov    rbx,rdi
    0x2ce3d37: mov    esi,0x1
    0x2ce3d3c: mov    edx,0x1
    0x2ce3d41: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3d46: mov    r14,rax
    0x2ce3d49: test   r14,r14
    0x2ce3d4c: je     2ce3d72
    0x2ce3d4e: mov    rdi,rbx
    0x2ce3d51: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3d56: cmp    eax,0x2
    0x2ce3d59: jl     2ce3d72
    0x2ce3d5b: mov    esi,0x2
    0x2ce3d60: mov    rdi,rbx
    0x2ce3d63: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3d68: mov    rdi,r14
    0x2ce3d6b: mov    esi,eax
    0x2ce3d6d: call   1e26170 <GameCore::Unit::Instance::RemoveAbilityCount(GameCore::UnitAbilityTypes)@plt>
    0x2ce3d72: xor    eax,eax
    0x2ce3d74: add    rsp,0x8
    0x2ce3d78: pop    rbx
    0x2ce3d79: pop    r14
    0x2ce3d7b: ret
    */
    xp2::unimplemented(0x2ce3d30);
}

// XP2 pending 0x2ce3d80
int32_t IUnitAbility::lChangeAbilityCount(lua_State * L) {
    /* XP2 assembly
    0x2ce3d80: push   rbp
    0x2ce3d81: push   r14
    0x2ce3d83: push   rbx
    0x2ce3d84: mov    rbx,rdi
    0x2ce3d87: mov    esi,0x1
    0x2ce3d8c: mov    edx,0x1
    0x2ce3d91: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3d96: mov    r14,rax
    0x2ce3d99: test   r14,r14
    0x2ce3d9c: je     2ce3dd8
    0x2ce3d9e: mov    rdi,rbx
    0x2ce3da1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3da6: cmp    eax,0x3
    0x2ce3da9: jl     2ce3dd8
    0x2ce3dab: mov    esi,0x2
    0x2ce3db0: mov    rdi,rbx
    0x2ce3db3: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3db8: mov    ebp,eax
    0x2ce3dba: mov    esi,0x3
    0x2ce3dbf: mov    rdi,rbx
    0x2ce3dc2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce3dc7: mov    rdi,r14
    0x2ce3dca: mov    esi,ebp
    0x2ce3dcc: mov    edx,eax
    0x2ce3dce: call   1f57650 <GameCore::Unit::Instance::ChangeAbilityCount(GameCore::UnitAbilityTypes, int)@plt>
    0x2ce3dd3: movzx  esi,al
    0x2ce3dd6: jmp    2ce3dda
    0x2ce3dd8: xor    esi,esi
    0x2ce3dda: mov    rdi,rbx
    0x2ce3ddd: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce3de2: mov    eax,0x1
    0x2ce3de7: pop    rbx
    0x2ce3de8: pop    r14
    0x2ce3dea: pop    rbp
    0x2ce3deb: ret
    */
    xp2::unimplemented(0x2ce3d80);
}

// XP2 pending 0x2ce3df0
int32_t IUnitAbility::lHasAbility(lua_State * L) {
    /* XP2 assembly
    0x2ce3df0: push   r14
    0x2ce3df2: push   rbx
    0x2ce3df3: push   rax
    0x2ce3df4: mov    rbx,rdi
    0x2ce3df7: mov    esi,0x1
    0x2ce3dfc: mov    edx,0x1
    0x2ce3e01: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3e06: mov    r14,rax
    0x2ce3e09: test   r14,r14
    0x2ce3e0c: je     2ce3e37
    0x2ce3e0e: mov    rdi,rbx
    0x2ce3e11: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3e16: cmp    eax,0x2
    0x2ce3e19: jl     2ce3e37
    0x2ce3e1b: mov    esi,0x2
    0x2ce3e20: mov    rdi,rbx
    0x2ce3e23: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3e28: mov    rdi,r14
    0x2ce3e2b: mov    esi,eax
    0x2ce3e2d: call   1f496d0 <GameCore::Unit::Instance::HasAbility(GameCore::UnitAbilityTypes) const@plt>
    0x2ce3e32: movzx  esi,al
    0x2ce3e35: jmp    2ce3e39
    0x2ce3e37: xor    esi,esi
    0x2ce3e39: mov    rdi,rbx
    0x2ce3e3c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce3e41: mov    eax,0x1
    0x2ce3e46: add    rsp,0x8
    0x2ce3e4a: pop    rbx
    0x2ce3e4b: pop    r14
    0x2ce3e4d: ret
    */
    xp2::unimplemented(0x2ce3df0);
}

// XP2 pending 0x2ce3e50
int32_t IUnitAbility::lGetAbilityCount(lua_State * L) {
    /* XP2 assembly
    0x2ce3e50: push   r14
    0x2ce3e52: push   rbx
    0x2ce3e53: push   rax
    0x2ce3e54: mov    rbx,rdi
    0x2ce3e57: mov    esi,0x1
    0x2ce3e5c: mov    edx,0x1
    0x2ce3e61: call   1e26880 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce3e66: mov    r14,rax
    0x2ce3e69: test   r14,r14
    0x2ce3e6c: je     2ce3e99
    0x2ce3e6e: mov    rdi,rbx
    0x2ce3e71: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3e76: cmp    eax,0x2
    0x2ce3e79: jl     2ce3e99
    0x2ce3e7b: mov    esi,0x2
    0x2ce3e80: mov    rdi,rbx
    0x2ce3e83: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce3e88: mov    rdi,r14
    0x2ce3e8b: mov    esi,eax
    0x2ce3e8d: call   1f1bc50 <GameCore::Unit::Instance::GetAbilityCount(GameCore::UnitAbilityTypes) const@plt>
    0x2ce3e92: mov    rdi,rbx
    0x2ce3e95: mov    esi,eax
    0x2ce3e97: jmp    2ce3e9e
    0x2ce3e99: xor    esi,esi
    0x2ce3e9b: mov    rdi,rbx
    0x2ce3e9e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce3ea3: mov    eax,0x1
    0x2ce3ea8: add    rsp,0x8
    0x2ce3eac: pop    rbx
    0x2ce3ead: pop    r14
    0x2ce3eaf: ret
    */
    xp2::unimplemented(0x2ce3e50);
}

} // namespace GameCore::Lua
