
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitGreatPerson
// XP2 pending 0x27b0f60
GameCore::Cache::Lua::IUnitGreatPerson::IUnitGreatPerson() {
    /* XP2 assembly
    0x27b0f60: mov    rax,QWORD PTR [rip+0x1355c09]        # 3b06b70 <vtable for GameCore::Cache::Lua::IUnitGreatPerson+0x4f150>
    0x27b0f67: add    rax,0x10
    0x27b0f6b: mov    QWORD PTR [rdi],rax
    0x27b0f6e: ret
    */
    throw "TODO: reconstruct 0x27b0f60";
}
// XP2 pending 0x27b0a40
void GameCore::Cache::Lua::IUnitGreatPerson::Register(lua_State * L) {
    /* XP2 assembly
    0x27b0a40: push   r14
    0x27b0a42: push   rbx
    0x27b0a43: push   rax
    0x27b0a44: mov    r14,QWORD PTR [rip+0x1365ca5]        # 3b166f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::ms_pkInitializer-0xec650>
    0x27b0a4b: cmp    QWORD PTR [r14],0x0
    0x27b0a4f: je     27b0a59
    0x27b0a51: add    rsp,0x8
    0x27b0a55: pop    rbx
    0x27b0a56: pop    r14
    0x27b0a58: ret
    0x27b0a59: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27b0a5e: lea    rdx,[rip+0x763541]        # 2f13fa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0x56>
    0x27b0a65: mov    edi,0x8
    0x27b0a6a: mov    ecx,0x1b
    0x27b0a6f: mov    r8d,0x33
    0x27b0a75: xor    r9d,r9d
    0x27b0a78: mov    esi,eax
    0x27b0a7a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27b0a7f: mov    rbx,rax
    0x27b0a82: mov    QWORD PTR [rbx],0x0
    0x27b0a89: mov    rdi,rbx
    0x27b0a8c: call   1f078a0 <GameCore::Cache::Lua::IUnitGreatPerson::IUnitGreatPerson()@plt>
    0x27b0a91: mov    rdi,QWORD PTR [r14]
    0x27b0a94: mov    QWORD PTR [r14],rbx
    0x27b0a97: test   rdi,rdi
    0x27b0a9a: je     27b0a51
    0x27b0a9c: add    rsp,0x8
    0x27b0aa0: pop    rbx
    0x27b0aa1: pop    r14
    0x27b0aa3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27b0a40";
}
// XP2 pending 0x27b0ac0
void GameCore::Cache::Lua::IUnitGreatPerson::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27b0ac0: push   rbp
    0x27b0ac1: push   rbx
    0x27b0ac2: push   rax
    0x27b0ac3: mov    ebp,edx
    0x27b0ac5: mov    rbx,rsi
    0x27b0ac8: mov    rsi,QWORD PTR [rip+0x1365c11]        # 3b166e0 <GameCore::Cache::Lua::IUnitGreatPerson::lIsGreatPerson(lua_State*)+0x1365760>
    0x27b0acf: lea    rcx,[rip+0x76352d]        # 2f14003 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xb3>
    0x27b0ad6: xor    edx,edx
    0x27b0ad8: xor    r8d,r8d
    0x27b0adb: mov    rdi,rbx
    0x27b0ade: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0ae3: lea    rdx,[rip+0x76351a]        # 2f14004 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xb4>
    0x27b0aea: mov    rdi,rbx
    0x27b0aed: mov    esi,ebp
    0x27b0aef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0af4: mov    rsi,QWORD PTR [rip+0x136a5e5]        # 3b1b0e0 <GameCore::Cache::Lua::IUnitGreatPerson::lGetIndividual(lua_State*)+0x136a150>
    0x27b0afb: lea    rcx,[rip+0x763510]        # 2f14012 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xc2>
    0x27b0b02: xor    edx,edx
    0x27b0b04: xor    r8d,r8d
    0x27b0b07: mov    rdi,rbx
    0x27b0b0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0b0f: lea    rdx,[rip+0x7634fd]        # 2f14013 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xc3>
    0x27b0b16: mov    rdi,rbx
    0x27b0b19: mov    esi,ebp
    0x27b0b1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0b20: mov    rsi,QWORD PTR [rip+0x135b619]        # 3b0c140 <GameCore::Cache::Lua::IUnitGreatPerson::lGetClass(lua_State*)+0x135b1a0>
    0x27b0b27: lea    rcx,[rip+0x7634f3]        # 2f14021 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xd1>
    0x27b0b2e: xor    edx,edx
    0x27b0b30: xor    r8d,r8d
    0x27b0b33: mov    rdi,rbx
    0x27b0b36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0b3b: lea    rdx,[rip+0x7634e0]        # 2f14022 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xd2>
    0x27b0b42: mov    rdi,rbx
    0x27b0b45: mov    esi,ebp
    0x27b0b47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0b4c: mov    rsi,QWORD PTR [rip+0x135d965]        # 3b0e4b8 <GameCore::Cache::Lua::IUnitGreatPerson::lGetActionCharges(lua_State*)+0x135d508>
    0x27b0b53: lea    rcx,[rip+0x762d34]        # 2f1388e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2de>
    0x27b0b5a: xor    edx,edx
    0x27b0b5c: xor    r8d,r8d
    0x27b0b5f: mov    rdi,rbx
    0x27b0b62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0b67: lea    rdx,[rip+0x762d21]        # 2f1388f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2df>
    0x27b0b6e: mov    rdi,rbx
    0x27b0b71: mov    esi,ebp
    0x27b0b73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0b78: mov    rsi,QWORD PTR [rip+0x136c8f9]        # 3b1d478 <GameCore::Cache::Lua::IUnitGreatPerson::lHasPassiveEffect(lua_State*)+0x136c4b8>
    0x27b0b7f: lea    rcx,[rip+0x7634a5]        # 2f1402b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xdb>
    0x27b0b86: xor    edx,edx
    0x27b0b88: xor    r8d,r8d
    0x27b0b8b: mov    rdi,rbx
    0x27b0b8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0b93: lea    rdx,[rip+0x763492]        # 2f1402c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xdc>
    0x27b0b9a: mov    rdi,rbx
    0x27b0b9d: mov    esi,ebp
    0x27b0b9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0ba4: mov    rsi,QWORD PTR [rip+0x135e925]        # 3b0f4d0 <GameCore::Cache::Lua::IUnitGreatPerson::lGetPassiveNameText(lua_State*)+0x135e840>
    0x27b0bab: lea    rcx,[rip+0x76348b]        # 2f1403d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xed>
    0x27b0bb2: xor    edx,edx
    0x27b0bb4: xor    r8d,r8d
    0x27b0bb7: mov    rdi,rbx
    0x27b0bba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0bbf: lea    rdx,[rip+0x763478]        # 2f1403e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xee>
    0x27b0bc6: mov    rdi,rbx
    0x27b0bc9: mov    esi,ebp
    0x27b0bcb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0bd0: mov    rsi,QWORD PTR [rip+0x135b199]        # 3b0bd70 <GameCore::Cache::Lua::IUnitGreatPerson::lGetPassiveEffectText(lua_State*)+0x135b080>
    0x27b0bd7: lea    rcx,[rip+0x763473]        # 2f14051 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0x101>
    0x27b0bde: xor    edx,edx
    0x27b0be0: xor    r8d,r8d
    0x27b0be3: mov    rdi,rbx
    0x27b0be6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0beb: lea    rdx,[rip+0x763460]        # 2f14052 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0x102>
    0x27b0bf2: mov    rdi,rbx
    0x27b0bf5: mov    esi,ebp
    0x27b0bf7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0bfc: mov    rsi,QWORD PTR [rip+0x1361e4d]        # 3b12a50 <GameCore::Cache::Lua::IUnitGreatPerson::lGetActivationHighlightPlots(lua_State*)+0x1361d00>
    0x27b0c03: lea    rcx,[rip+0x7630ab]        # 2f13cb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb5>
    0x27b0c0a: xor    edx,edx
    0x27b0c0c: xor    r8d,r8d
    0x27b0c0f: mov    rdi,rbx
    0x27b0c12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0c17: lea    rdx,[rip+0x763098]        # 2f13cb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb6>
    0x27b0c1e: mov    rdi,rbx
    0x27b0c21: mov    esi,ebp
    0x27b0c23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0c28: mov    rsi,QWORD PTR [rip+0x1360911]        # 3b11540 <GameCore::Cache::Lua::IUnitGreatPerson::lGetAreaHighlightPlots(lua_State*)+0x1360700>
    0x27b0c2f: lea    rcx,[rip+0x76309c]        # 2f13cd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd2>
    0x27b0c36: xor    edx,edx
    0x27b0c38: xor    r8d,r8d
    0x27b0c3b: mov    rdi,rbx
    0x27b0c3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0c43: lea    rdx,[rip+0x763089]        # 2f13cd3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd3>
    0x27b0c4a: mov    rdi,rbx
    0x27b0c4d: mov    esi,ebp
    0x27b0c4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0c54: mov    rsi,QWORD PTR [rip+0x13567f5]        # 3b07450 <GameCore::Cache::Lua::IUnitGreatPerson::lGetUnit(lua_State*)+0x1356520>
    0x27b0c5b: lea    rcx,[rip+0x76304a]        # 2f13cac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xac>
    0x27b0c62: xor    edx,edx
    0x27b0c64: xor    r8d,r8d
    0x27b0c67: mov    rdi,rbx
    0x27b0c6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0c6f: lea    rdx,[rip+0x763037]        # 2f13cad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xad>
    0x27b0c76: mov    rdi,rbx
    0x27b0c79: mov    esi,ebp
    0x27b0c7b: add    rsp,0x8
    0x27b0c7f: pop    rbx
    0x27b0c80: pop    rbp
    0x27b0c81: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b0ac0";
}
// XP2 pending 0x27b0ab0
void GameCore::Cache::Lua::IUnitGreatPerson::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b0ab0: jmp    1f08690 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b0ab0";
}
// XP2 pending 0x27af6c0
const char * GameCore::Cache::Lua::IUnitGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x27af6c0: lea    rax,[rip+0x764364]        # 2f13a2b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x47b>
    0x27af6c7: ret
    */
    throw "TODO: reconstruct 0x27af6c0";
}
// XP2 pending 0x27b0f80
int32 GameCore::Cache::Lua::IUnitGreatPerson::lIsGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x27b0f80: mov    rsi,QWORD PTR [rip+0x136c0f1]        # 3b1d078 <GameCore::Cache::Unit::GreatPerson::IsGreatPerson() const+0x1319c48>
    0x27b0f87: xor    edx,edx
    0x27b0f89: jmp    1f87690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0f80";
}
// XP2 pending 0x27b0f90
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetIndividual(lua_State * L) {
    /* XP2 assembly
    0x27b0f90: mov    rsi,QWORD PTR [rip+0x13602b9]        # 3b11250 <GameCore::Cache::Unit::GreatPerson::GetIndividual() const+0x130e060>
    0x27b0f97: xor    edx,edx
    0x27b0f99: jmp    1eeac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0f90";
}
// XP2 pending 0x27b0fa0
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetClass(lua_State * L) {
    /* XP2 assembly
    0x27b0fa0: mov    rsi,QWORD PTR [rip+0x136d2f1]        # 3b1e298 <GameCore::Cache::Unit::GreatPerson::GetClass() const+0x131b098>
    0x27b0fa7: xor    edx,edx
    0x27b0fa9: jmp    1ee0f80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0fa0";
}
// XP2 pending 0x27b0fb0
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x27b0fb0: mov    rsi,QWORD PTR [rip+0x1361df1]        # 3b12da8 <GameCore::Cache::Unit::GreatPerson::GetActionCharges() const+0x130fb98>
    0x27b0fb7: xor    edx,edx
    0x27b0fb9: jmp    1ee35a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0fb0";
}
// XP2 pending 0x27b0fc0
int32 GameCore::Cache::Lua::IUnitGreatPerson::lHasPassiveEffect(lua_State * L) {
    /* XP2 assembly
    0x27b0fc0: mov    rsi,QWORD PTR [rip+0x13585c1]        # 3b09588 <GameCore::Cache::Unit::GreatPerson::HasPassiveEffect() const+0x1306368>
    0x27b0fc7: xor    edx,edx
    0x27b0fc9: jmp    1f87690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0fc0";
}
// XP2 pending 0x27b0c90
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetPassiveNameText(lua_State * L) {
    /* XP2 assembly
    0x27b0c90: push   r14
    0x27b0c92: push   rbx
    0x27b0c93: push   rax
    0x27b0c94: mov    rbx,rdi
    0x27b0c97: mov    esi,0x1
    0x27b0c9c: mov    edx,0x1
    0x27b0ca1: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0ca6: mov    r14,rsp
    0x27b0ca9: mov    rdi,r14
    0x27b0cac: mov    rsi,rax
    0x27b0caf: call   1e4b780 <GameCore::Cache::Unit::GreatPerson::GetPassiveNameText() const@plt>
    0x27b0cb4: mov    rdi,r14
    0x27b0cb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b0cbc: mov    rdi,rbx
    0x27b0cbf: mov    rsi,rax
    0x27b0cc2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b0cc7: mov    rdi,rsp
    0x27b0cca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0ccf: mov    eax,0x1
    0x27b0cd4: add    rsp,0x8
    0x27b0cd8: pop    rbx
    0x27b0cd9: pop    r14
    0x27b0cdb: ret
    0x27b0cdc: mov    rbx,rax
    0x27b0cdf: mov    rdi,rsp
    0x27b0ce2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0ce7: mov    rdi,rbx
    0x27b0cea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b0c90";
}
// XP2 pending 0x27b0cf0
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetPassiveEffectText(lua_State * L) {
    /* XP2 assembly
    0x27b0cf0: push   r14
    0x27b0cf2: push   rbx
    0x27b0cf3: push   rax
    0x27b0cf4: mov    rbx,rdi
    0x27b0cf7: mov    esi,0x1
    0x27b0cfc: mov    edx,0x1
    0x27b0d01: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0d06: mov    r14,rsp
    0x27b0d09: mov    rdi,r14
    0x27b0d0c: mov    rsi,rax
    0x27b0d0f: call   1ea0760 <GameCore::Cache::Unit::GreatPerson::GetPassiveEffectText() const@plt>
    0x27b0d14: mov    rdi,r14
    0x27b0d17: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b0d1c: mov    rdi,rbx
    0x27b0d1f: mov    rsi,rax
    0x27b0d22: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b0d27: mov    rdi,rsp
    0x27b0d2a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0d2f: mov    eax,0x1
    0x27b0d34: add    rsp,0x8
    0x27b0d38: pop    rbx
    0x27b0d39: pop    r14
    0x27b0d3b: ret
    0x27b0d3c: mov    rbx,rax
    0x27b0d3f: mov    rdi,rsp
    0x27b0d42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0d47: mov    rdi,rbx
    0x27b0d4a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b0cf0";
}
// XP2 pending 0x27b0d50
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetActivationHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0d50: push   rbp
    0x27b0d51: push   r15
    0x27b0d53: push   r14
    0x27b0d55: push   rbx
    0x27b0d56: sub    rsp,0x428
    0x27b0d5d: mov    r14,rdi
    0x27b0d60: mov    esi,0x1
    0x27b0d65: mov    edx,0x1
    0x27b0d6a: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0d6f: mov    rbx,rax
    0x27b0d72: mov    esi,0x2
    0x27b0d77: mov    edx,0xffffffff
    0x27b0d7c: mov    rdi,r14
    0x27b0d7f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27b0d84: mov    ebp,eax
    0x27b0d86: mov    r15,rsp
    0x27b0d89: mov    rdi,r15
    0x27b0d8c: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b0d91: mov    rdi,rbx
    0x27b0d94: mov    rsi,r15
    0x27b0d97: mov    edx,ebp
    0x27b0d99: call   1e8ffe0 <GameCore::Cache::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27b0d9e: mov    rdi,rsp
    0x27b0da1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0da6: test   eax,eax
    0x27b0da8: je     27b0e07
    0x27b0daa: mov    rdi,rsp
    0x27b0dad: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0db2: xor    edx,edx
    0x27b0db4: mov    rdi,r14
    0x27b0db7: mov    esi,eax
    0x27b0db9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0dbe: mov    rdi,rsp
    0x27b0dc1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0dc6: test   eax,eax
    0x27b0dc8: jle    27b0e07
    0x27b0dca: xor    ebx,ebx
    0x27b0dcc: mov    r15,rsp
    0x27b0dcf: nop
    0x27b0dd0: mov    rdi,r15
    0x27b0dd3: mov    rsi,rbx
    0x27b0dd6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b0ddb: mov    esi,DWORD PTR [rax]
    0x27b0ddd: mov    rdi,r14
    0x27b0de0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0de5: add    rbx,0x1
    0x27b0de9: mov    esi,0xfffffffe
    0x27b0dee: mov    rdi,r14
    0x27b0df1: mov    edx,ebx
    0x27b0df3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0df8: mov    rdi,r15
    0x27b0dfb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e00: cdqe
    0x27b0e02: cmp    rbx,rax
    0x27b0e05: jl     27b0dd0
    0x27b0e07: mov    rdi,rsp
    0x27b0e0a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0e0f: mov    eax,0x1
    0x27b0e14: add    rsp,0x428
    0x27b0e1b: pop    rbx
    0x27b0e1c: pop    r14
    0x27b0e1e: pop    r15
    0x27b0e20: pop    rbp
    0x27b0e21: ret
    0x27b0e22: jmp    27b0e24
    0x27b0e24: mov    rbx,rax
    0x27b0e27: mov    rdi,rsp
    0x27b0e2a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0e2f: mov    rdi,rbx
    0x27b0e32: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b0d50";
}
// XP2 pending 0x27b0e40
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetAreaHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0e40: push   r15
    0x27b0e42: push   r14
    0x27b0e44: push   rbx
    0x27b0e45: sub    rsp,0x430
    0x27b0e4c: mov    r14,rdi
    0x27b0e4f: mov    esi,0x1
    0x27b0e54: mov    edx,0x1
    0x27b0e59: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0e5e: mov    rbx,rax
    0x27b0e61: lea    r15,[rsp+0x8]
    0x27b0e66: mov    rdi,r15
    0x27b0e69: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b0e6e: mov    rdi,rbx
    0x27b0e71: mov    rsi,r15
    0x27b0e74: call   1e1ead0 <GameCore::Cache::Unit::GreatPerson::GetAreaHighlightPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&) const@plt>
    0x27b0e79: lea    rdi,[rsp+0x8]
    0x27b0e7e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e83: test   eax,eax
    0x27b0e85: je     27b0ef7
    0x27b0e87: lea    rdi,[rsp+0x8]
    0x27b0e8c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e91: xor    edx,edx
    0x27b0e93: mov    rdi,r14
    0x27b0e96: mov    esi,eax
    0x27b0e98: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0e9d: lea    rdi,[rsp+0x8]
    0x27b0ea2: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0ea7: test   eax,eax
    0x27b0ea9: jle    27b0ef7
    0x27b0eab: xor    ebx,ebx
    0x27b0ead: lea    r15,[rsp+0x8]
    0x27b0eb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b0ec0: mov    rdi,r15
    0x27b0ec3: mov    rsi,rbx
    0x27b0ec6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b0ecb: mov    esi,DWORD PTR [rax]
    0x27b0ecd: mov    rdi,r14
    0x27b0ed0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0ed5: add    rbx,0x1
    0x27b0ed9: mov    esi,0xfffffffe
    0x27b0ede: mov    rdi,r14
    0x27b0ee1: mov    edx,ebx
    0x27b0ee3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0ee8: mov    rdi,r15
    0x27b0eeb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0ef0: cdqe
    0x27b0ef2: cmp    rbx,rax
    0x27b0ef5: jl     27b0ec0
    0x27b0ef7: lea    rdi,[rsp+0x8]
    0x27b0efc: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0f01: mov    eax,0x1
    0x27b0f06: add    rsp,0x430
    0x27b0f0d: pop    rbx
    0x27b0f0e: pop    r14
    0x27b0f10: pop    r15
    0x27b0f12: ret
    0x27b0f13: jmp    27b0f15
    0x27b0f15: mov    rbx,rax
    0x27b0f18: lea    rdi,[rsp+0x8]
    0x27b0f1d: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0f22: mov    rdi,rbx
    0x27b0f25: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b0e40";
}
// XP2 pending 0x27b0f30
int32 GameCore::Cache::Lua::IUnitGreatPerson::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b0f30: push   rbx
    0x27b0f31: mov    rbx,rdi
    0x27b0f34: mov    esi,0x1
    0x27b0f39: mov    edx,0x1
    0x27b0f3e: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0f43: mov    rdi,rax
    0x27b0f46: call   1ec3870 <GameCore::Cache::Unit::GreatPerson::GetUnit() const@plt>
    0x27b0f4b: mov    rdi,rbx
    0x27b0f4e: mov    rsi,rax
    0x27b0f51: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b0f56: mov    eax,0x1
    0x27b0f5b: pop    rbx
    0x27b0f5c: ret
    */
    throw "TODO: reconstruct 0x27b0f30";
}
#endif // XP2 scaffold
