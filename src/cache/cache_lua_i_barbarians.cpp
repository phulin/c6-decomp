
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IBarbarians
// XP2 pending 0x276f570
GameCore::Cache::Lua::IBarbarians::IBarbarians() {
    /* XP2 assembly
    0x276f570: mov    rax,QWORD PTR [rip+0x13ac3c9]        # 3b1b940 <vtable for GameCore::Cache::Lua::IBarbarians+0x65990>
    0x276f577: add    rax,0x10
    0x276f57b: mov    QWORD PTR [rdi],rax
    0x276f57e: ret
    */
    throw "TODO: reconstruct 0x276f570";
}
// XP2 pending 0x276efe0
void GameCore::Cache::Lua::IBarbarians::Register(lua_State * L) {
    /* XP2 assembly
    0x276efe0: push   r14
    0x276efe2: push   rbx
    0x276efe3: push   rax
    0x276efe4: mov    r14,QWORD PTR [rip+0x139b43d]        # 3b0a428 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::ms_pkInitializer-0xf8508>
    0x276efeb: cmp    QWORD PTR [r14],0x0
    0x276efef: je     276eff9
    0x276eff1: add    rsp,0x8
    0x276eff5: pop    rbx
    0x276eff6: pop    r14
    0x276eff8: ret
    0x276eff9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276effe: lea    rdx,[rip+0x79a8b5]        # 2f098ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x5a>
    0x276f005: mov    edi,0x8
    0x276f00a: mov    ecx,0x1a
    0x276f00f: mov    r8d,0x33
    0x276f015: xor    r9d,r9d
    0x276f018: mov    esi,eax
    0x276f01a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x276f01f: mov    rbx,rax
    0x276f022: mov    QWORD PTR [rbx],0x0
    0x276f029: mov    rdi,rbx
    0x276f02c: call   1eb2560 <GameCore::Cache::Lua::IBarbarians::IBarbarians()@plt>
    0x276f031: mov    rdi,QWORD PTR [r14]
    0x276f034: mov    QWORD PTR [r14],rbx
    0x276f037: test   rdi,rdi
    0x276f03a: je     276eff1
    0x276f03c: add    rsp,0x8
    0x276f040: pop    rbx
    0x276f041: pop    r14
    0x276f043: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x276efe0";
}
// XP2 pending 0x276f060
void GameCore::Cache::Lua::IBarbarians::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x276f060: push   rbp
    0x276f061: push   rbx
    0x276f062: push   rax
    0x276f063: mov    ebp,edx
    0x276f065: mov    rbx,rsi
    0x276f068: mov    rsi,QWORD PTR [rip+0x139f729]        # 3b0e798 <GameCore::Cache::Lua::IBarbarians::lGetTribeIndexAtLocation(lua_State*)+0x139f208>
    0x276f06f: lea    rcx,[rip+0x79a89c]        # 2f09912 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xb2>
    0x276f076: xor    edx,edx
    0x276f078: xor    r8d,r8d
    0x276f07b: mov    rdi,rbx
    0x276f07e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f083: lea    rdx,[rip+0x79a889]        # 2f09913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xb3>
    0x276f08a: mov    rdi,rbx
    0x276f08d: mov    esi,ebp
    0x276f08f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f094: mov    rsi,QWORD PTR [rip+0x13b2d85]        # 3b21e20 <GameCore::Cache::Lua::IBarbarians::lGetTribeType(lua_State*)+0x13b2880>
    0x276f09b: lea    rcx,[rip+0x79a889]        # 2f0992b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xcb>
    0x276f0a2: xor    edx,edx
    0x276f0a4: xor    r8d,r8d
    0x276f0a7: mov    rdi,rbx
    0x276f0aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f0af: lea    rdx,[rip+0x79a876]        # 2f0992c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xcc>
    0x276f0b6: mov    rdi,rbx
    0x276f0b9: mov    esi,ebp
    0x276f0bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f0c0: mov    rsi,QWORD PTR [rip+0x13aa429]        # 3b194f0 <GameCore::Cache::Lua::IBarbarians::lGetTribeNameType(lua_State*)+0x13a9f40>
    0x276f0c7: lea    rcx,[rip+0x79a86b]        # 2f09939 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xd9>
    0x276f0ce: xor    edx,edx
    0x276f0d0: xor    r8d,r8d
    0x276f0d3: mov    rdi,rbx
    0x276f0d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f0db: lea    rdx,[rip+0x79a858]        # 2f0993a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xda>
    0x276f0e2: mov    rdi,rbx
    0x276f0e5: mov    esi,ebp
    0x276f0e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f0ec: mov    rsi,QWORD PTR [rip+0x139f89d]        # 3b0e990 <GameCore::Cache::Lua::IBarbarians::lGetTribeCampLocation(lua_State*)+0x139f680>
    0x276f0f3: lea    rcx,[rip+0x79a851]        # 2f0994b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xeb>
    0x276f0fa: xor    edx,edx
    0x276f0fc: xor    r8d,r8d
    0x276f0ff: mov    rdi,rbx
    0x276f102: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f107: lea    rdx,[rip+0x79a83e]        # 2f0994c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0xec>
    0x276f10e: mov    rdi,rbx
    0x276f111: mov    esi,ebp
    0x276f113: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f118: mov    rsi,QWORD PTR [rip+0x13af5e1]        # 3b1e700 <GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPointsRequired(lua_State*)+0x13af140>
    0x276f11f: lea    rcx,[rip+0x79a83b]        # 2f09961 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x101>
    0x276f126: xor    edx,edx
    0x276f128: xor    r8d,r8d
    0x276f12b: mov    rdi,rbx
    0x276f12e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f133: lea    rdx,[rip+0x79a828]        # 2f09962 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x102>
    0x276f13a: mov    rdi,rbx
    0x276f13d: mov    esi,ebp
    0x276f13f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f144: mov    rsi,QWORD PTR [rip+0x13ae24d]        # 3b1d398 <GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPoints(lua_State*)+0x13addc8>
    0x276f14b: lea    rcx,[rip+0x79a831]        # 2f09983 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x123>
    0x276f152: xor    edx,edx
    0x276f154: xor    r8d,r8d
    0x276f157: mov    rdi,rbx
    0x276f15a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f15f: lea    rdx,[rip+0x79a81e]        # 2f09984 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x124>
    0x276f166: mov    rdi,rbx
    0x276f169: mov    esi,ebp
    0x276f16b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f170: mov    rsi,QWORD PTR [rip+0x13a21c1]        # 3b11338 <GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPercent(lua_State*)+0x13a1d58>
    0x276f177: lea    rcx,[rip+0x79a81f]        # 2f0999d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x13d>
    0x276f17e: xor    edx,edx
    0x276f180: xor    r8d,r8d
    0x276f183: mov    rdi,rbx
    0x276f186: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f18b: lea    rdx,[rip+0x79a80c]        # 2f0999e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x13e>
    0x276f192: mov    rdi,rbx
    0x276f195: mov    esi,ebp
    0x276f197: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f19c: mov    rsi,QWORD PTR [rip+0x139c705]        # 3b0b8a8 <GameCore::Cache::Lua::IBarbarians::lGetTribeConversionDisabledHelp(lua_State*)+0x139c538>
    0x276f1a3: lea    rcx,[rip+0x79a80e]        # 2f099b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x158>
    0x276f1aa: xor    edx,edx
    0x276f1ac: xor    r8d,r8d
    0x276f1af: mov    rdi,rbx
    0x276f1b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f1b7: lea    rdx,[rip+0x79a7fb]        # 2f099b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x159>
    0x276f1be: mov    rdi,rbx
    0x276f1c1: mov    esi,ebp
    0x276f1c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f1c8: mov    rsi,QWORD PTR [rip+0x1397611]        # 3b067e0 <GameCore::Cache::Lua::IBarbarians::lGetTribeBribeTurnsRemaining(lua_State*)+0x13971f0>
    0x276f1cf: lea    rcx,[rip+0x79a802]        # 2f099d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x178>
    0x276f1d6: xor    edx,edx
    0x276f1d8: xor    r8d,r8d
    0x276f1db: mov    rdi,rbx
    0x276f1de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f1e3: lea    rdx,[rip+0x79a7ef]        # 2f099d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x179>
    0x276f1ea: mov    rdi,rbx
    0x276f1ed: mov    esi,ebp
    0x276f1ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f1f4: mov    rsi,QWORD PTR [rip+0x13a0f55]        # 3b10150 <GameCore::Cache::Lua::IBarbarians::lGetTribeInciteTargetPlayer(lua_State*)+0x13a0b50>
    0x276f1fb: lea    rcx,[rip+0x79a7f3]        # 2f099f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x195>
    0x276f202: xor    edx,edx
    0x276f204: xor    r8d,r8d
    0x276f207: mov    rdi,rbx
    0x276f20a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f20f: lea    rdx,[rip+0x79a7e0]        # 2f099f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x196>
    0x276f216: mov    rdi,rbx
    0x276f219: mov    esi,ebp
    0x276f21b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f220: mov    rsi,QWORD PTR [rip+0x13a6511]        # 3b15738 <GameCore::Cache::Lua::IBarbarians::lGetTribeInciteSourcePlayer(lua_State*)+0x13a6128>
    0x276f227: lea    rcx,[rip+0x79a7e3]        # 2f09a11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1b1>
    0x276f22e: xor    edx,edx
    0x276f230: xor    r8d,r8d
    0x276f233: mov    rdi,rbx
    0x276f236: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f23b: lea    rdx,[rip+0x79a7d0]        # 2f09a12 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1b2>
    0x276f242: mov    rdi,rbx
    0x276f245: mov    esi,ebp
    0x276f247: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f24c: mov    rsi,QWORD PTR [rip+0x13a014d]        # 3b0f3a0 <GameCore::Cache::Lua::IBarbarians::lGetTribeInciteCost(lua_State*)+0x139fd80>
    0x276f253: lea    rcx,[rip+0x79a7d3]        # 2f09a2d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1cd>
    0x276f25a: xor    edx,edx
    0x276f25c: xor    r8d,r8d
    0x276f25f: mov    rdi,rbx
    0x276f262: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f267: lea    rdx,[rip+0x79a7c0]        # 2f09a2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1ce>
    0x276f26e: mov    rdi,rbx
    0x276f271: mov    esi,ebp
    0x276f273: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f278: mov    rsi,QWORD PTR [rip+0x13aae21]        # 3b1a0a0 <GameCore::Cache::Lua::IBarbarians::lGetTribeInciteTargets(lua_State*)+0x13aaca0>
    0x276f27f: lea    rcx,[rip+0x79a7bb]        # 2f09a41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1e1>
    0x276f286: xor    edx,edx
    0x276f288: xor    r8d,r8d
    0x276f28b: mov    rdi,rbx
    0x276f28e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f293: lea    rdx,[rip+0x79a7a8]        # 2f09a42 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1e2>
    0x276f29a: mov    rdi,rbx
    0x276f29d: mov    esi,ebp
    0x276f29f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f2a4: mov    rsi,QWORD PTR [rip+0x1397d45]        # 3b06ff0 <GameCore::Cache::Lua::IBarbarians::lGetTribeRansomUnit(lua_State*)+0x1397af0>
    0x276f2ab: lea    rcx,[rip+0x79a7a6]        # 2f09a58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1f8>
    0x276f2b2: xor    edx,edx
    0x276f2b4: xor    r8d,r8d
    0x276f2b7: mov    rdi,rbx
    0x276f2ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f2bf: lea    rdx,[rip+0x79a793]        # 2f09a59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1f9>
    0x276f2c6: mov    rdi,rbx
    0x276f2c9: mov    esi,ebp
    0x276f2cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f2d0: mov    rsi,QWORD PTR [rip+0x13aae19]        # 3b1a0f0 <GameCore::Cache::Lua::IBarbarians::lIsClanExcludeUnitType(lua_State*)+0x13aaac0>
    0x276f2d7: lea    rcx,[rip+0x79a78e]        # 2f09a6c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x20c>
    0x276f2de: xor    edx,edx
    0x276f2e0: xor    r8d,r8d
    0x276f2e3: mov    rdi,rbx
    0x276f2e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276f2eb: lea    rdx,[rip+0x79a77b]        # 2f09a6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x20d>
    0x276f2f2: mov    rdi,rbx
    0x276f2f5: mov    esi,ebp
    0x276f2f7: add    rsp,0x8
    0x276f2fb: pop    rbx
    0x276f2fc: pop    rbp
    0x276f2fd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x276f060";
}
// XP2 pending 0x276f050
void GameCore::Cache::Lua::IBarbarians::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276f050: jmp    1eb4730 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x276f050";
}
// XP2 pending 0x276ff30
const char * GameCore::Cache::Lua::IBarbarians::GetTypeName() {
    /* XP2 assembly
    0x276ff30: lea    rax,[rip+0x799b4c]        # 2f09a83 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x223>
    0x276ff37: ret
    */
    throw "TODO: reconstruct 0x276ff30";
}
// XP2 pending 0x276f590
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeIndexAtLocation(lua_State * L) {
    /* XP2 assembly
    0x276f590: mov    rsi,QWORD PTR [rip+0x13ae6c1]        # 3b1dc58 <GameCore::Cache::Barbarian::Manager::GetTribeIndexAtLocation(int, int) const+0x1415248>
    0x276f597: xor    edx,edx
    0x276f599: jmp    1e08190 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f590";
}
// XP2 pending 0x276f5a0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeType(lua_State * L) {
    /* XP2 assembly
    0x276f5a0: mov    rsi,QWORD PTR [rip+0x139f041]        # 3b0e5e8 <GameCore::Cache::Barbarian::Manager::GetTribeType(int) const+0x1405b88>
    0x276f5a7: xor    edx,edx
    0x276f5a9: jmp    1f68d30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::BarbarianTribeTypes, int>(lua_State*, GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5a0";
}
// XP2 pending 0x276f5b0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeNameType(lua_State * L) {
    /* XP2 assembly
    0x276f5b0: mov    rsi,QWORD PTR [rip+0x13ac0c9]        # 3b1b680 <GameCore::Cache::Barbarian::Manager::GetTribeNameType(int) const+0x1412bf0>
    0x276f5b7: xor    edx,edx
    0x276f5b9: jmp    1eec7e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::BarbarianNameTypes, int>(lua_State*, GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5b0";
}
// XP2 pending 0x276f310
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeCampLocation(lua_State * L) {
    /* XP2 assembly
    0x276f310: push   r14
    0x276f312: push   rbx
    0x276f313: push   rax
    0x276f314: mov    rbx,rdi
    0x276f317: mov    esi,0x1
    0x276f31c: mov    edx,0x1
    0x276f321: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f326: mov    r14,rax
    0x276f329: mov    esi,0x2
    0x276f32e: mov    rdi,rbx
    0x276f331: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f336: mov    rdi,rsp
    0x276f339: mov    rsi,r14
    0x276f33c: mov    edx,eax
    0x276f33e: call   1e4d7d0 <GameCore::Cache::Barbarian::Manager::GetTribeCampLocation(int) const@plt>
    0x276f343: mov    esi,DWORD PTR [rsp]
    0x276f346: mov    rdi,rbx
    0x276f349: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f34e: mov    esi,DWORD PTR [rsp+0x4]
    0x276f352: mov    rdi,rbx
    0x276f355: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f35a: mov    eax,0x2
    0x276f35f: add    rsp,0x8
    0x276f363: pop    rbx
    0x276f364: pop    r14
    0x276f366: ret
    */
    throw "TODO: reconstruct 0x276f310";
}
// XP2 pending 0x276f5c0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPointsRequired(lua_State * L) {
    /* XP2 assembly
    0x276f5c0: mov    rsi,QWORD PTR [rip+0x13afc11]        # 3b1f1d8 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPointsRequired(int) const+0x14166d8>
    0x276f5c7: xor    edx,edx
    0x276f5c9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5c0";
}
// XP2 pending 0x276f5d0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPoints(lua_State * L) {
    /* XP2 assembly
    0x276f5d0: mov    rsi,QWORD PTR [rip+0x13aa039]        # 3b19610 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPoints(int) const+0x1410ae0>
    0x276f5d7: xor    edx,edx
    0x276f5d9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5d0";
}
// XP2 pending 0x276f5e0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeConversionPercent(lua_State * L) {
    /* XP2 assembly
    0x276f5e0: mov    rsi,QWORD PTR [rip+0x13a4a39]        # 3b14020 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPercent(int) const+0x140b4c0>
    0x276f5e7: xor    edx,edx
    0x276f5e9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5e0";
}
// XP2 pending 0x276f370
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeConversionDisabledHelp(lua_State * L) {
    /* XP2 assembly
    0x276f370: push   rbp
    0x276f371: push   r14
    0x276f373: push   rbx
    0x276f374: sub    rsp,0x80
    0x276f37b: mov    r14,rdi
    0x276f37e: mov    esi,0x1
    0x276f383: mov    edx,0x1
    0x276f388: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f38d: mov    rbp,rax
    0x276f390: mov    esi,0x2
    0x276f395: mov    rdi,r14
    0x276f398: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f39d: mov    rbx,rsp
    0x276f3a0: mov    rdi,rbx
    0x276f3a3: mov    rsi,rbp
    0x276f3a6: mov    edx,eax
    0x276f3a8: call   1f2dd00 <GameCore::Cache::Barbarian::Manager::GetTribeConversionDisabledHelp(int) const@plt>
    0x276f3ad: mov    rdi,rbx
    0x276f3b0: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x276f3b5: xor    ebp,ebp
    0x276f3b7: test   al,al
    0x276f3b9: jne    276f3d3
    0x276f3bb: mov    rdi,rsp
    0x276f3be: call   1e68110 <Localization::String::toUTF8()@plt>
    0x276f3c3: mov    ebp,0x1
    0x276f3c8: mov    rdi,r14
    0x276f3cb: mov    rsi,rax
    0x276f3ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f3d3: mov    rdi,rsp
    0x276f3d6: call   1e2f960 <Localization::String::~String()@plt>
    0x276f3db: mov    eax,ebp
    0x276f3dd: add    rsp,0x80
    0x276f3e4: pop    rbx
    0x276f3e5: pop    r14
    0x276f3e7: pop    rbp
    0x276f3e8: ret
    0x276f3e9: mov    rbx,rax
    0x276f3ec: mov    rdi,rsp
    0x276f3ef: call   1e2f960 <Localization::String::~String()@plt>
    0x276f3f4: mov    rdi,rbx
    0x276f3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276f370";
}
// XP2 pending 0x276f5f0
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeBribeTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x276f5f0: mov    rsi,QWORD PTR [rip+0x139aae1]        # 3b0a0d8 <GameCore::Cache::Barbarian::Manager::GetTribeBribeTurnsRemaining(int, GameCore::PlayerTypes) const+0x14014a8>
    0x276f5f7: xor    edx,edx
    0x276f5f9: jmp    1f5b150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276f5f0";
}
// XP2 pending 0x276f600
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeInciteTargetPlayer(lua_State * L) {
    /* XP2 assembly
    0x276f600: mov    rsi,QWORD PTR [rip+0x13b1139]        # 3b20740 <GameCore::Cache::Barbarian::Manager::GetTribeInciteTargetPlayer(int) const+0x1417a80>
    0x276f607: xor    edx,edx
    0x276f609: jmp    1f20fa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f600";
}
// XP2 pending 0x276f610
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeInciteSourcePlayer(lua_State * L) {
    /* XP2 assembly
    0x276f610: mov    rsi,QWORD PTR [rip+0x139cc59]        # 3b0c270 <GameCore::Cache::Barbarian::Manager::GetTribeInciteSourcePlayer(int) const+0x1403560>
    0x276f617: xor    edx,edx
    0x276f619: jmp    1f20fa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x276f610";
}
// XP2 pending 0x276f620
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeInciteCost(lua_State * L) {
    /* XP2 assembly
    0x276f620: mov    rsi,QWORD PTR [rip+0x13b14e1]        # 3b20b08 <GameCore::Cache::Barbarian::Manager::GetTribeInciteCost(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const+0x1417da8>
    0x276f627: xor    edx,edx
    0x276f629: jmp    1f413d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276f620";
}
// XP2 pending 0x276f400
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeInciteTargets(lua_State * L) {
    /* XP2 assembly
    0x276f400: push   rbp
    0x276f401: push   r15
    0x276f403: push   r14
    0x276f405: push   rbx
    0x276f406: sub    rsp,0x28
    0x276f40a: mov    r14,rdi
    0x276f40d: mov    esi,0x1
    0x276f412: mov    edx,0x1
    0x276f417: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f41c: mov    r15,rax
    0x276f41f: mov    esi,0x2
    0x276f424: mov    rdi,r14
    0x276f427: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f42c: mov    ebp,eax
    0x276f42e: mov    esi,0x3
    0x276f433: mov    rdi,r14
    0x276f436: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x276f43b: mov    ecx,0xffffffff
    0x276f440: test   eax,eax
    0x276f442: jne    276f453
    0x276f444: mov    esi,0x3
    0x276f449: mov    rdi,r14
    0x276f44c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f451: mov    ecx,eax
    0x276f453: lea    rbx,[rsp+0x8]
    0x276f458: mov    rdi,rbx
    0x276f45b: mov    rsi,r15
    0x276f45e: mov    edx,ebp
    0x276f460: call   1f2d2e0 <GameCore::Cache::Barbarian::Manager::GetTribeInciteTargets(int, GameCore::PlayerTypes) const@plt>
    0x276f465: mov    rdi,rbx
    0x276f468: call   1e5c150 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::size() const@plt>
    0x276f46d: xor    edx,edx
    0x276f46f: mov    rdi,r14
    0x276f472: mov    esi,eax
    0x276f474: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f479: lea    rbp,[rsp+0x8]
    0x276f47e: mov    rdi,rbp
    0x276f481: call   1e94c50 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::begin()@plt>
    0x276f486: mov    rbx,rax
    0x276f489: mov    rdi,rbp
    0x276f48c: call   1f96030 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::end()@plt>
    0x276f491: mov    r15,rax
    0x276f494: cmp    rbx,r15
    0x276f497: je     276f4c5
    0x276f499: mov    ebp,0x1
    0x276f49e: xchg   ax,ax
    0x276f4a0: mov    esi,DWORD PTR [rbx]
    0x276f4a2: mov    rdi,r14
    0x276f4a5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f4aa: mov    esi,0xfffffffe
    0x276f4af: mov    rdi,r14
    0x276f4b2: mov    edx,ebp
    0x276f4b4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276f4b9: add    ebp,0x1
    0x276f4bc: add    rbx,0x4
    0x276f4c0: cmp    r15,rbx
    0x276f4c3: jne    276f4a0
    0x276f4c5: lea    rdi,[rsp+0x8]
    0x276f4ca: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x276f4cf: mov    eax,0x1
    0x276f4d4: add    rsp,0x28
    0x276f4d8: pop    rbx
    0x276f4d9: pop    r14
    0x276f4db: pop    r15
    0x276f4dd: pop    rbp
    0x276f4de: ret
    0x276f4df: jmp    276f4e1
    0x276f4e1: mov    rbx,rax
    0x276f4e4: lea    rdi,[rsp+0x8]
    0x276f4e9: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x276f4ee: mov    rdi,rbx
    0x276f4f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276f400";
}
// XP2 pending 0x276f500
int32 GameCore::Cache::Lua::IBarbarians::lGetTribeRansomUnit(lua_State * L) {
    /* XP2 assembly
    0x276f500: push   rbp
    0x276f501: push   r15
    0x276f503: push   r14
    0x276f505: push   rbx
    0x276f506: push   rax
    0x276f507: mov    rbx,rdi
    0x276f50a: mov    r14d,0x1
    0x276f510: mov    esi,0x1
    0x276f515: mov    edx,0x1
    0x276f51a: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f51f: mov    r15,rax
    0x276f522: mov    esi,0x2
    0x276f527: mov    rdi,rbx
    0x276f52a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f52f: mov    ebp,eax
    0x276f531: mov    esi,0x3
    0x276f536: mov    rdi,rbx
    0x276f539: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f53e: mov    rdi,r15
    0x276f541: mov    esi,ebp
    0x276f543: mov    edx,eax
    0x276f545: call   1f23700 <GameCore::Cache::Barbarian::Manager::GetTribeRansomUnit(int, GameCore::PlayerTypes) const@plt>
    0x276f54a: test   rax,rax
    0x276f54d: je     276f55c
    0x276f54f: mov    rdi,rbx
    0x276f552: mov    rsi,rax
    0x276f555: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x276f55a: jmp    276f55f
    0x276f55c: xor    r14d,r14d
    0x276f55f: mov    eax,r14d
    0x276f562: add    rsp,0x8
    0x276f566: pop    rbx
    0x276f567: pop    r14
    0x276f569: pop    r15
    0x276f56b: pop    rbp
    0x276f56c: ret
    */
    throw "TODO: reconstruct 0x276f500";
}
// XP2 pending 0x276f630
int32 GameCore::Cache::Lua::IBarbarians::lIsClanExcludeUnitType(lua_State * L) {
    /* XP2 assembly
    0x276f630: mov    rsi,QWORD PTR [rip+0x13b23d9]        # 3b21a10 <GameCore::Cache::Barbarian::Manager::IsClanExcludeUnitType(GameCore::UnitTypes) const+0x1418b00>
    0x276f637: xor    edx,edx
    0x276f639: jmp    1e669c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State*, bool (GameCore::Cache::Barbarian::Manager::*)(GameCore::UnitTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276f630";
}
#endif // XP2 scaffold
