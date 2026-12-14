
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IUnit
// XP2 pending 0x28146f0
GameCore::Cache::Lua::XP2::IUnit::IUnit() {
    /* XP2 assembly
    0x28146f0: push   rbx
    0x28146f1: mov    rbx,rdi
    0x28146f4: call   1f08910 <GameCore::Cache::Lua::IUnit::IUnit()@plt>
    0x28146f9: mov    rax,QWORD PTR [rip+0x130bdb8]        # 3b204b8 <vtable for GameCore::Cache::Lua::XP2::IUnit+0x675c8>
    0x2814700: add    rax,0x10
    0x2814704: mov    QWORD PTR [rbx],rax
    0x2814707: pop    rbx
    0x2814708: ret
    */
    throw "TODO: reconstruct 0x28146f0";
}
// XP2 pending 0x2814590
void GameCore::Cache::Lua::XP2::IUnit::Register(lua_State * L) {
    /* XP2 assembly
    0x2814590: push   r14
    0x2814592: push   rbx
    0x2814593: push   rax
    0x2814594: mov    r14,QWORD PTR [rip+0x12f1d0d]        # 3b062a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::ms_pkInitializer-0xfc698>
    0x281459b: cmp    QWORD PTR [r14],0x0
    0x281459f: je     28145a9
    0x28145a1: add    rsp,0x8
    0x28145a5: pop    rbx
    0x28145a6: pop    r14
    0x28145a8: ret
    0x28145a9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28145ae: lea    rdx,[rip+0x702d53]        # 2f17308 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x28>
    0x28145b5: mov    edi,0x8
    0x28145ba: mov    ecx,0x16
    0x28145bf: mov    r8d,0x33
    0x28145c5: xor    r9d,r9d
    0x28145c8: mov    esi,eax
    0x28145ca: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28145cf: mov    rbx,rax
    0x28145d2: mov    QWORD PTR [rbx],0x0
    0x28145d9: mov    rdi,rbx
    0x28145dc: call   1f1bd60 <GameCore::Cache::Lua::XP2::IUnit::IUnit()@plt>
    0x28145e1: mov    rdi,QWORD PTR [r14]
    0x28145e4: mov    QWORD PTR [r14],rbx
    0x28145e7: test   rdi,rdi
    0x28145ea: je     28145a1
    0x28145ec: add    rsp,0x8
    0x28145f0: pop    rbx
    0x28145f1: pop    r14
    0x28145f3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2814590";
}
// XP2 pending 0x2814600
void GameCore::Cache::Lua::XP2::IUnit::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2814600: push   rbp
    0x2814601: push   rbx
    0x2814602: push   rax
    0x2814603: mov    ebp,edx
    0x2814605: mov    rbx,rsi
    0x2814608: call   1ed8b00 <GameCore::Cache::Lua::IUnit::PushMethods(lua_State*, int)@plt>
    0x281460d: mov    rsi,QWORD PTR [rip+0x1307764]        # 3b1bd78 <GameCore::Cache::Lua::XP2::IUnit::lGetRockBand(lua_State*)+0x1307708>
    0x2814614: lea    rcx,[rip+0x702d42]        # 2f1735d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x7d>
    0x281461b: xor    edx,edx
    0x281461d: xor    r8d,r8d
    0x2814620: mov    rdi,rbx
    0x2814623: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814628: lea    rdx,[rip+0x702d2f]        # 2f1735e <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x7e>
    0x281462f: mov    rdi,rbx
    0x2814632: mov    esi,ebp
    0x2814634: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2814639: mov    rsi,QWORD PTR [rip+0x12f7868]        # 3b0bea8 <GameCore::Cache::Lua::XP2::IUnit::lGetUpgradeResourceCost(lua_State*)+0x12f7808>
    0x2814640: lea    rcx,[rip+0x702d23]        # 2f1736a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x8a>
    0x2814647: xor    edx,edx
    0x2814649: xor    r8d,r8d
    0x281464c: mov    rdi,rbx
    0x281464f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814654: lea    rdx,[rip+0x702d10]        # 2f1736b <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x8b>
    0x281465b: mov    rdi,rbx
    0x281465e: mov    esi,ebp
    0x2814660: add    rsp,0x8
    0x2814664: pop    rbx
    0x2814665: pop    rbp
    0x2814666: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2814600";
}
// XP2 pending 0x2814670
int32 GameCore::Cache::Lua::XP2::IUnit::lGetRockBand(lua_State * L) {
    /* XP2 assembly
    0x2814670: push   rbx
    0x2814671: mov    rbx,rdi
    0x2814674: mov    esi,0x1
    0x2814679: mov    edx,0x1
    0x281467e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2814683: mov    rdi,rax
    0x2814686: call   1e57f50 <GameCore::Cache::Unit::Instance::GetRockBand() const@plt>
    0x281468b: mov    rdi,rbx
    0x281468e: mov    rsi,rax
    0x2814691: call   1f18460 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::Push(lua_State*, GameCore::Cache::Unit::RockBand*)@plt>
    0x2814696: mov    eax,0x1
    0x281469b: pop    rbx
    0x281469c: ret
    */
    throw "TODO: reconstruct 0x2814670";
}
// XP2 pending 0x28146a0
int32 GameCore::Cache::Lua::XP2::IUnit::lGetUpgradeResourceCost(lua_State * L) {
    /* XP2 assembly
    0x28146a0: push   rbp
    0x28146a1: push   r14
    0x28146a3: push   rbx
    0x28146a4: mov    r14,rdi
    0x28146a7: mov    esi,0x1
    0x28146ac: mov    edx,0x1
    0x28146b1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x28146b6: mov    rbx,rax
    0x28146b9: mov    rdi,rbx
    0x28146bc: call   1e979e0 <GameCore::Cache::Unit::Instance::GetUpgradeResource() const@plt>
    0x28146c1: mov    ebp,eax
    0x28146c3: mov    rdi,rbx
    0x28146c6: call   1f229b0 <GameCore::Cache::Unit::Instance::GetUpgradeResourceCost() const@plt>
    0x28146cb: mov    ebx,eax
    0x28146cd: mov    rdi,r14
    0x28146d0: mov    esi,ebp
    0x28146d2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28146d7: mov    rdi,r14
    0x28146da: mov    esi,ebx
    0x28146dc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28146e1: mov    eax,0x2
    0x28146e6: pop    rbx
    0x28146e7: pop    r14
    0x28146e9: pop    rbp
    0x28146ea: ret
    */
    throw "TODO: reconstruct 0x28146a0";
}
#endif // XP2 scaffold
