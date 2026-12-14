
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitAbility
// XP2 pending 0x27af8e0
GameCore::Cache::Lua::IUnitAbility::IUnitAbility() {
    /* XP2 assembly
    0x27af8e0: mov    rax,QWORD PTR [rip+0x136fca9]        # 3b1f590 <vtable for GameCore::Cache::Lua::IUnitAbility+0x67cc0>
    0x27af8e7: add    rax,0x10
    0x27af8eb: mov    QWORD PTR [rdi],rax
    0x27af8ee: ret
    */
    throw "TODO: reconstruct 0x27af8e0";
}
// XP2 pending 0x27af740
void GameCore::Cache::Lua::IUnitAbility::Register(lua_State * L) {
    /* XP2 assembly
    0x27af740: push   r14
    0x27af742: push   rbx
    0x27af743: push   rax
    0x27af744: mov    r14,QWORD PTR [rip+0x135853d]        # 3b07c88 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::ms_pkInitializer-0xfb0a8>
    0x27af74b: cmp    QWORD PTR [r14],0x0
    0x27af74f: je     27af759
    0x27af751: add    rsp,0x8
    0x27af755: pop    rbx
    0x27af756: pop    r14
    0x27af758: ret
    0x27af759: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27af75e: lea    rdx,[rip+0x7643a3]        # 2f13b08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>+0x48>
    0x27af765: mov    edi,0x8
    0x27af76a: mov    ecx,0x19
    0x27af76f: mov    r8d,0x33
    0x27af775: xor    r9d,r9d
    0x27af778: mov    esi,eax
    0x27af77a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27af77f: mov    rbx,rax
    0x27af782: mov    QWORD PTR [rbx],0x0
    0x27af789: mov    rdi,rbx
    0x27af78c: call   1e40420 <GameCore::Cache::Lua::IUnitAbility::IUnitAbility()@plt>
    0x27af791: mov    rdi,QWORD PTR [r14]
    0x27af794: mov    QWORD PTR [r14],rbx
    0x27af797: test   rdi,rdi
    0x27af79a: je     27af751
    0x27af79c: add    rsp,0x8
    0x27af7a0: pop    rbx
    0x27af7a1: pop    r14
    0x27af7a3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27af740";
}
// XP2 pending 0x27af7c0
void GameCore::Cache::Lua::IUnitAbility::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27af7c0: push   rbp
    0x27af7c1: push   rbx
    0x27af7c2: push   rax
    0x27af7c3: mov    ebp,edx
    0x27af7c5: mov    rbx,rsi
    0x27af7c8: mov    rsi,QWORD PTR [rip+0x1357351]        # 3b06b20 <GameCore::Cache::Lua::IUnitAbility::lGetAbilities(lua_State*)+0x1357320>
    0x27af7cf: lea    rcx,[rip+0x76438b]        # 2f13b61 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>+0xa1>
    0x27af7d6: xor    edx,edx
    0x27af7d8: xor    r8d,r8d
    0x27af7db: mov    rdi,rbx
    0x27af7de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27af7e3: lea    rdx,[rip+0x764378]        # 2f13b62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>+0xa2>
    0x27af7ea: mov    rdi,rbx
    0x27af7ed: mov    esi,ebp
    0x27af7ef: add    rsp,0x8
    0x27af7f3: pop    rbx
    0x27af7f4: pop    rbp
    0x27af7f5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27af7c0";
}
// XP2 pending 0x27af7b0
void GameCore::Cache::Lua::IUnitAbility::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27af7b0: jmp    1f10590 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27af7b0";
}
// XP2 pending 0x27af6b0
const char * GameCore::Cache::Lua::IUnitAbility::GetTypeName() {
    /* XP2 assembly
    0x27af6b0: lea    rax,[rip+0x764363]        # 2f13a1a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x46a>
    0x27af6b7: ret
    */
    throw "TODO: reconstruct 0x27af6b0";
}
// XP2 pending 0x27af800
int32 GameCore::Cache::Lua::IUnitAbility::lGetAbilities(lua_State * L) {
    /* XP2 assembly
    0x27af800: push   rbp
    0x27af801: push   r15
    0x27af803: push   r14
    0x27af805: push   rbx
    0x27af806: sub    rsp,0x18
    0x27af80a: mov    r14,rdi
    0x27af80d: mov    esi,0x1
    0x27af812: mov    edx,0x1
    0x27af817: call   1fa7510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::GetInstance(lua_State*, int, bool)@plt>
    0x27af81c: mov    rbx,rax
    0x27af81f: mov    rbp,rsp
    0x27af822: mov    rdi,rbp
    0x27af825: call   1e42c60 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27af82a: mov    rdi,rbx
    0x27af82d: call   1e83fc0 <GameCore::Cache::Unit::Ability::GetAbilities() const@plt>
    0x27af832: mov    rdi,rbp
    0x27af835: mov    rsi,rax
    0x27af838: call   1eb5f10 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27af83d: mov    rdi,rsp
    0x27af840: call   1e730c0 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27af845: xor    edx,edx
    0x27af847: mov    rdi,r14
    0x27af84a: mov    esi,eax
    0x27af84c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27af851: mov    rbp,rsp
    0x27af854: mov    rdi,rbp
    0x27af857: call   1e4c110 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27af85c: mov    rbx,rax
    0x27af85f: mov    rdi,rbp
    0x27af862: call   1ee4750 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27af867: mov    r15,rax
    0x27af86a: cmp    rbx,r15
    0x27af86d: je     27af8a5
    0x27af86f: mov    ebp,0x1
    0x27af874: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27af880: mov    esi,DWORD PTR [rbx]
    0x27af882: mov    rdi,r14
    0x27af885: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27af88a: mov    esi,0xfffffffe
    0x27af88f: mov    rdi,r14
    0x27af892: mov    edx,ebp
    0x27af894: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27af899: add    ebp,0x1
    0x27af89c: add    rbx,0x4
    0x27af8a0: cmp    r15,rbx
    0x27af8a3: jne    27af880
    0x27af8a5: mov    rdi,rsp
    0x27af8a8: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27af8ad: mov    eax,0x1
    0x27af8b2: add    rsp,0x18
    0x27af8b6: pop    rbx
    0x27af8b7: pop    r14
    0x27af8b9: pop    r15
    0x27af8bb: pop    rbp
    0x27af8bc: ret
    0x27af8bd: jmp    27af8bf
    0x27af8bf: mov    rbx,rax
    0x27af8c2: mov    rdi,rsp
    0x27af8c5: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27af8ca: mov    rdi,rbx
    0x27af8cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27af800";
}
#endif // XP2 scaffold
