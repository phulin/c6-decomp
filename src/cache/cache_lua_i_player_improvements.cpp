
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerImprovements
// XP2 pending 0x27a5010
GameCore::Cache::Lua::IPlayerImprovements::IPlayerImprovements() {
    /* XP2 assembly
    0x27a5010: mov    rax,QWORD PTR [rip+0x1376281]        # 3b1b298 <vtable for GameCore::Cache::Lua::IPlayerImprovements+0x640c8>
    0x27a5017: add    rax,0x10
    0x27a501b: mov    QWORD PTR [rdi],rax
    0x27a501e: ret
    */
    throw "TODO: reconstruct 0x27a5010";
}
// XP2 pending 0x27a4e70
void GameCore::Cache::Lua::IPlayerImprovements::Register(lua_State * L) {
    /* XP2 assembly
    0x27a4e70: push   r14
    0x27a4e72: push   rbx
    0x27a4e73: push   rax
    0x27a4e74: mov    r14,QWORD PTR [rip+0x136e475]        # 3b132f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::ms_pkInitializer-0xef9c0>
    0x27a4e7b: cmp    QWORD PTR [r14],0x0
    0x27a4e7f: je     27a4e89
    0x27a4e81: add    rsp,0x8
    0x27a4e85: pop    rbx
    0x27a4e86: pop    r14
    0x27a4e88: ret
    0x27a4e89: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a4e8e: lea    rdx,[rip+0x76c7b3]        # 2f11648 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>+0x68>
    0x27a4e95: mov    edi,0x8
    0x27a4e9a: mov    ecx,0x1b
    0x27a4e9f: mov    r8d,0x33
    0x27a4ea5: xor    r9d,r9d
    0x27a4ea8: mov    esi,eax
    0x27a4eaa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a4eaf: mov    rbx,rax
    0x27a4eb2: mov    QWORD PTR [rbx],0x0
    0x27a4eb9: mov    rdi,rbx
    0x27a4ebc: call   1ed5f30 <GameCore::Cache::Lua::IPlayerImprovements::IPlayerImprovements()@plt>
    0x27a4ec1: mov    rdi,QWORD PTR [r14]
    0x27a4ec4: mov    QWORD PTR [r14],rbx
    0x27a4ec7: test   rdi,rdi
    0x27a4eca: je     27a4e81
    0x27a4ecc: add    rsp,0x8
    0x27a4ed0: pop    rbx
    0x27a4ed1: pop    r14
    0x27a4ed3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a4e70";
}
// XP2 pending 0x27a4ef0
void GameCore::Cache::Lua::IPlayerImprovements::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a4ef0: push   rbp
    0x27a4ef1: push   rbx
    0x27a4ef2: push   rax
    0x27a4ef3: mov    ebp,edx
    0x27a4ef5: mov    rbx,rsi
    0x27a4ef8: mov    rsi,QWORD PTR [rip+0x13615e9]        # 3b064e8 <GameCore::Cache::Lua::IPlayerImprovements::lGetImprovementPlots(lua_State*)+0x13615b8>
    0x27a4eff: lea    rcx,[rip+0x76c7a2]        # 2f116a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>+0xc8>
    0x27a4f06: xor    edx,edx
    0x27a4f08: xor    r8d,r8d
    0x27a4f0b: mov    rdi,rbx
    0x27a4f0e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a4f13: lea    rdx,[rip+0x76c78f]        # 2f116a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>+0xc9>
    0x27a4f1a: mov    rdi,rbx
    0x27a4f1d: mov    esi,ebp
    0x27a4f1f: add    rsp,0x8
    0x27a4f23: pop    rbx
    0x27a4f24: pop    rbp
    0x27a4f25: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a4ef0";
}
// XP2 pending 0x27a4ee0
void GameCore::Cache::Lua::IPlayerImprovements::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a4ee0: jmp    1e25780 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a4ee0";
}
// XP2 pending 0x279e9e0
const char * GameCore::Cache::Lua::IPlayerImprovements::GetTypeName() {
    /* XP2 assembly
    0x279e9e0: lea    rax,[rip+0x77191c]        # 2f10303 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x343>
    0x279e9e7: ret
    */
    throw "TODO: reconstruct 0x279e9e0";
}
// XP2 pending 0x27a4f30
int32 GameCore::Cache::Lua::IPlayerImprovements::lGetImprovementPlots(lua_State * L) {
    /* XP2 assembly
    0x27a4f30: push   rbp
    0x27a4f31: push   r15
    0x27a4f33: push   r14
    0x27a4f35: push   rbx
    0x27a4f36: sub    rsp,0x18
    0x27a4f3a: mov    r14,rdi
    0x27a4f3d: mov    esi,0x1
    0x27a4f42: mov    edx,0x1
    0x27a4f47: call   1eabd80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4f4c: mov    rbx,rax
    0x27a4f4f: test   rbx,rbx
    0x27a4f52: je     27a4fdd
    0x27a4f58: mov    rbp,rsp
    0x27a4f5b: mov    rdi,rbp
    0x27a4f5e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a4f63: mov    rdi,rbx
    0x27a4f66: mov    rsi,rbp
    0x27a4f69: call   1e5fd20 <GameCore::Cache::Player::Improvements::GetImprovementPlots(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27a4f6e: mov    rdi,rsp
    0x27a4f71: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a4f76: xor    edx,edx
    0x27a4f78: mov    rdi,r14
    0x27a4f7b: mov    esi,eax
    0x27a4f7d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a4f82: mov    rbp,rsp
    0x27a4f85: mov    rdi,rbp
    0x27a4f88: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a4f8d: mov    rbx,rax
    0x27a4f90: mov    rdi,rbp
    0x27a4f93: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a4f98: mov    r15,rax
    0x27a4f9b: cmp    rbx,r15
    0x27a4f9e: je     27a4fd5
    0x27a4fa0: mov    ebp,0x1
    0x27a4fa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a4fb0: mov    esi,DWORD PTR [rbx]
    0x27a4fb2: mov    rdi,r14
    0x27a4fb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a4fba: mov    esi,0xfffffffe
    0x27a4fbf: mov    rdi,r14
    0x27a4fc2: mov    edx,ebp
    0x27a4fc4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a4fc9: add    ebp,0x1
    0x27a4fcc: add    rbx,0x4
    0x27a4fd0: cmp    r15,rbx
    0x27a4fd3: jne    27a4fb0
    0x27a4fd5: mov    rdi,rsp
    0x27a4fd8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a4fdd: mov    eax,0x1
    0x27a4fe2: add    rsp,0x18
    0x27a4fe6: pop    rbx
    0x27a4fe7: pop    r14
    0x27a4fe9: pop    r15
    0x27a4feb: pop    rbp
    0x27a4fec: ret
    0x27a4fed: jmp    27a4fef
    0x27a4fef: mov    rbx,rax
    0x27a4ff2: mov    rdi,rsp
    0x27a4ff5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a4ffa: mov    rdi,rbx
    0x27a4ffd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a4f30";
}
#endif // XP2 scaffold
