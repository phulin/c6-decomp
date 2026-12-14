
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IAiGrandStrategic
// XP2 pending 0x276edd0
GameCore::Cache::Lua::IAiGrandStrategic::IAiGrandStrategic() {
    /* XP2 assembly
    0x276edd0: mov    rax,QWORD PTR [rip+0x13aa551]        # 3b19328 <vtable for GameCore::Cache::Lua::IAiGrandStrategic+0x633e8>
    0x276edd7: add    rax,0x10
    0x276eddb: mov    QWORD PTR [rdi],rax
    0x276edde: ret
    */
    throw "TODO: reconstruct 0x276edd0";
}
// XP2 pending 0x276e7e0
void GameCore::Cache::Lua::IAiGrandStrategic::Register(lua_State * L) {
    /* XP2 assembly
    0x276e7e0: push   r14
    0x276e7e2: push   rbx
    0x276e7e3: push   rax
    0x276e7e4: mov    r14,QWORD PTR [rip+0x13a8f75]        # 3b17760 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::ms_pkInitializer-0xeb1c0>
    0x276e7eb: cmp    QWORD PTR [r14],0x0
    0x276e7ef: je     276e7f9
    0x276e7f1: add    rsp,0x8
    0x276e7f5: pop    rbx
    0x276e7f6: pop    r14
    0x276e7f8: ret
    0x276e7f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276e7fe: lea    rdx,[rip+0x79ae6c]        # 2f09671 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x51>
    0x276e805: mov    edi,0x8
    0x276e80a: mov    ecx,0x15
    0x276e80f: mov    r8d,0x33
    0x276e815: xor    r9d,r9d
    0x276e818: mov    esi,eax
    0x276e81a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x276e81f: mov    rbx,rax
    0x276e822: mov    QWORD PTR [rbx],0x0
    0x276e829: mov    rdi,rbx
    0x276e82c: call   1f6a7a0 <GameCore::Cache::Lua::IAiGrandStrategic::IAiGrandStrategic()@plt>
    0x276e831: mov    rdi,QWORD PTR [r14]
    0x276e834: mov    QWORD PTR [r14],rbx
    0x276e837: test   rdi,rdi
    0x276e83a: je     276e7f1
    0x276e83c: add    rsp,0x8
    0x276e840: pop    rbx
    0x276e841: pop    r14
    0x276e843: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x276e7e0";
}
// XP2 pending 0x276e860
void GameCore::Cache::Lua::IAiGrandStrategic::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x276e860: push   rbp
    0x276e861: push   rbx
    0x276e862: push   rax
    0x276e863: mov    ebp,edx
    0x276e865: mov    rbx,rsi
    0x276e868: mov    rsi,QWORD PTR [rip+0x13ac379]        # 3b1abe8 <GameCore::Cache::Lua::IAiGrandStrategic::lGetSettlementRecommendations(lua_State*)+0x13ac2e8>
    0x276e86f: lea    rcx,[rip+0x79ae59]        # 2f096cf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xaf>
    0x276e876: xor    edx,edx
    0x276e878: xor    r8d,r8d
    0x276e87b: mov    rdi,rbx
    0x276e87e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e883: lea    rdx,[rip+0x79ae46]        # 2f096d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xb0>
    0x276e88a: mov    rdi,rbx
    0x276e88d: mov    esi,ebp
    0x276e88f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e894: mov    rsi,QWORD PTR [rip+0x13b050d]        # 3b1eda8 <GameCore::Cache::Lua::IAiGrandStrategic::lGetCivicsRecommendations(lua_State*)+0x13b01d8>
    0x276e89b: lea    rcx,[rip+0x79ae4b]        # 2f096ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xcd>
    0x276e8a2: xor    edx,edx
    0x276e8a4: xor    r8d,r8d
    0x276e8a7: mov    rdi,rbx
    0x276e8aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e8af: lea    rdx,[rip+0x79ae38]        # 2f096ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xce>
    0x276e8b6: mov    rdi,rbx
    0x276e8b9: mov    esi,ebp
    0x276e8bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e8c0: mov    rsi,QWORD PTR [rip+0x13ad219]        # 3b1bae0 <GameCore::Cache::Lua::IAiGrandStrategic::lGetTechRecommendations(lua_State*)+0x13ace10>
    0x276e8c7: lea    rcx,[rip+0x79ae39]        # 2f09707 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xe7>
    0x276e8ce: xor    edx,edx
    0x276e8d0: xor    r8d,r8d
    0x276e8d3: mov    rdi,rbx
    0x276e8d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e8db: lea    rdx,[rip+0x79ae26]        # 2f09708 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xe8>
    0x276e8e2: mov    rdi,rbx
    0x276e8e5: mov    esi,ebp
    0x276e8e7: add    rsp,0x8
    0x276e8eb: pop    rbx
    0x276e8ec: pop    rbp
    0x276e8ed: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x276e860";
}
// XP2 pending 0x276e850
void GameCore::Cache::Lua::IAiGrandStrategic::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276e850: jmp    1e3de50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x276e850";
}
// XP2 pending 0x276efd0
const char * GameCore::Cache::Lua::IAiGrandStrategic::GetTypeName() {
    /* XP2 assembly
    0x276efd0: lea    rax,[rip+0x79a7cd]        # 2f097a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x184>
    0x276efd7: ret
    */
    throw "TODO: reconstruct 0x276efd0";
}
// XP2 pending 0x276e900
int32 GameCore::Cache::Lua::IAiGrandStrategic::lGetSettlementRecommendations(lua_State * L) {
    /* XP2 assembly
    0x276e900: push   rbp
    0x276e901: push   r15
    0x276e903: push   r14
    0x276e905: push   r13
    0x276e907: push   r12
    0x276e909: push   rbx
    0x276e90a: sub    rsp,0x18
    0x276e90e: mov    rbx,rdi
    0x276e911: mov    r14d,0x1
    0x276e917: mov    esi,0x1
    0x276e91c: mov    edx,0x1
    0x276e921: call   1e1aa90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e926: mov    rbp,rax
    0x276e929: mov    rdi,rbp
    0x276e92c: call   1e67950 <GameCore::Cache::AI::GrandStrategic::GetRecommendedSettlingScores() const@plt>
    0x276e931: mov    r15,rax
    0x276e934: mov    rdi,rbp
    0x276e937: call   1e69c60 <GameCore::Cache::AI::GrandStrategic::GetRecommendedSettlingSpots() const@plt>
    0x276e93c: mov    QWORD PTR [rsp+0x10],rax
    0x276e941: mov    esi,0x2
    0x276e946: mov    edx,0x3
    0x276e94b: mov    rdi,rbx
    0x276e94e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x276e953: mov    ebp,eax
    0x276e955: mov    rdi,r15
    0x276e958: call   1e2c490 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276e95d: xor    edx,edx
    0x276e95f: mov    rdi,rbx
    0x276e962: mov    esi,eax
    0x276e964: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e969: mov    rdi,r15
    0x276e96c: call   1e2c490 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276e971: cmp    eax,ebp
    0x276e973: cmovb  ebp,eax
    0x276e976: mov    rdi,rsp
    0x276e979: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x276e97e: test   ebp,ebp
    0x276e980: je     276eb97
    0x276e986: mov    ebp,ebp
    0x276e988: mov    r12,rsp
    0x276e98b: xor    r13d,r13d
    0x276e98e: xor    esi,esi
    0x276e990: mov    edx,0x24
    0x276e995: mov    rdi,rbx
    0x276e998: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e99d: mov    rdi,QWORD PTR [rsp+0x10]
    0x276e9a2: mov    rsi,r13
    0x276e9a5: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276e9aa: mov    esi,DWORD PTR [rax]
    0x276e9ac: mov    rdi,rbx
    0x276e9af: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276e9b4: mov    esi,0xfffffffe
    0x276e9b9: mov    rdi,rbx
    0x276e9bc: lea    rdx,[rip+0x79ad5c]        # 2f0971f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0xff>
    0x276e9c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e9c8: mov    rdi,r15
    0x276e9cb: mov    rsi,r13
    0x276e9ce: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276e9d3: add    rax,0x4
    0x276e9d7: mov    rdi,rax
    0x276e9da: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x276e9df: mov    rdi,rbx
    0x276e9e2: mov    esi,eax
    0x276e9e4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276e9e9: mov    esi,0xfffffffe
    0x276e9ee: mov    rdi,rbx
    0x276e9f1: lea    rdx,[rip+0x79ad38]        # 2f09730 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x110>
    0x276e9f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e9fd: mov    rdi,r15
    0x276ea00: mov    rsi,r13
    0x276ea03: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ea08: add    rax,0x8
    0x276ea0c: mov    rdi,rax
    0x276ea0f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ea14: mov    rdi,rbx
    0x276ea17: mov    esi,eax
    0x276ea19: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276ea1e: mov    esi,0xfffffffe
    0x276ea23: mov    rdi,rbx
    0x276ea26: lea    rdx,[rip+0x79ad11]        # 2f0973e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x11e>
    0x276ea2d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276ea32: mov    QWORD PTR [rsp+0x8],rbp
    0x276ea37: mov    ebp,r14d
    0x276ea3a: xor    r14d,r14d
    0x276ea3d: jmp    276ea44
    0x276ea3f: nop
    0x276ea40: add    r14,0x1
    0x276ea44: mov    rdi,r15
    0x276ea47: mov    rsi,r13
    0x276ea4a: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ea4f: add    rax,0x8
    0x276ea53: mov    rdi,rax
    0x276ea56: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ea5b: mov    eax,eax
    0x276ea5d: cmp    r14,rax
    0x276ea60: jae    276eb6e
    0x276ea66: mov    rdi,r15
    0x276ea69: mov    rsi,r13
    0x276ea6c: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ea71: add    rax,0x8
    0x276ea75: mov    rdi,rax
    0x276ea78: mov    rsi,r14
    0x276ea7b: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ea80: movzx  esi,BYTE PTR [rax]
    0x276ea83: mov    rdi,rbx
    0x276ea86: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x276ea8b: xor    eax,eax
    0x276ea8d: mov    rdi,r12
    0x276ea90: lea    rsi,[rip+0x79acb2]        # 2f09749 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x129>
    0x276ea97: mov    edx,r14d
    0x276ea9a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x276ea9f: mov    rdi,r12
    0x276eaa2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x276eaa7: mov    esi,0xfffffffe
    0x276eaac: mov    rdi,rbx
    0x276eaaf: mov    rdx,rax
    0x276eab2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276eab7: mov    rdi,r15
    0x276eaba: mov    rsi,r13
    0x276eabd: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276eac2: add    rax,0x20
    0x276eac6: mov    rdi,rax
    0x276eac9: mov    rsi,r14
    0x276eacc: call   1f6fe70 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ead1: mov    rdi,rax
    0x276ead4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x276ead9: mov    rdi,rbx
    0x276eadc: mov    rsi,rax
    0x276eadf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276eae4: xor    eax,eax
    0x276eae6: mov    rdi,r12
    0x276eae9: lea    rsi,[rip+0x79ac6a]        # 2f0975a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x13a>
    0x276eaf0: mov    edx,r14d
    0x276eaf3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x276eaf8: mov    rdi,r12
    0x276eafb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x276eb00: mov    esi,0xfffffffe
    0x276eb05: mov    rdi,rbx
    0x276eb08: mov    rdx,rax
    0x276eb0b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276eb10: mov    rdi,r15
    0x276eb13: mov    rsi,r13
    0x276eb16: call   1e04580 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276eb1b: add    rax,0x38
    0x276eb1f: mov    rdi,rax
    0x276eb22: mov    rsi,r14
    0x276eb25: call   1f6fe70 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276eb2a: mov    rdi,rax
    0x276eb2d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x276eb32: mov    rdi,rbx
    0x276eb35: mov    rsi,rax
    0x276eb38: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276eb3d: xor    eax,eax
    0x276eb3f: mov    rdi,r12
    0x276eb42: lea    rsi,[rip+0x79ac1f]        # 2f09768 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x148>
    0x276eb49: mov    edx,r14d
    0x276eb4c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x276eb51: mov    rdi,r12
    0x276eb54: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x276eb59: mov    esi,0xfffffffe
    0x276eb5e: mov    rdi,rbx
    0x276eb61: mov    rdx,rax
    0x276eb64: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276eb69: jmp    276ea40
    0x276eb6e: mov    esi,0xfffffffe
    0x276eb73: mov    rdi,rbx
    0x276eb76: mov    r14d,ebp
    0x276eb79: mov    edx,r14d
    0x276eb7c: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276eb81: mov    rbp,QWORD PTR [rsp+0x8]
    0x276eb86: add    r14d,0x1
    0x276eb8a: add    r13,0x1
    0x276eb8e: cmp    r13,rbp
    0x276eb91: jb     276e98e
    0x276eb97: mov    rdi,rsp
    0x276eb9a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276eb9f: mov    eax,0x1
    0x276eba4: add    rsp,0x18
    0x276eba8: pop    rbx
    0x276eba9: pop    r12
    0x276ebab: pop    r13
    0x276ebad: pop    r14
    0x276ebaf: pop    r15
    0x276ebb1: pop    rbp
    0x276ebb2: ret
    0x276ebb3: jmp    276ebb5
    0x276ebb5: mov    rbx,rax
    0x276ebb8: mov    rdi,rsp
    0x276ebbb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276ebc0: mov    rdi,rbx
    0x276ebc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276e900";
}
// XP2 pending 0x276ebd0
int32 GameCore::Cache::Lua::IAiGrandStrategic::lGetCivicsRecommendations(lua_State * L) {
    /* XP2 assembly
    0x276ebd0: push   rbp
    0x276ebd1: push   r15
    0x276ebd3: push   r14
    0x276ebd5: push   r13
    0x276ebd7: push   r12
    0x276ebd9: push   rbx
    0x276ebda: push   rax
    0x276ebdb: mov    r12,rdi
    0x276ebde: mov    esi,0x1
    0x276ebe3: mov    edx,0x1
    0x276ebe8: call   1e1aa90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::GetInstance(lua_State*, int, bool)@plt>
    0x276ebed: mov    rbx,rax
    0x276ebf0: mov    rdi,rbx
    0x276ebf3: call   1f38ed0 <GameCore::Cache::AI::GrandStrategic::GetRecommendedCivicScores() const@plt>
    0x276ebf8: mov    r14,rax
    0x276ebfb: mov    rdi,rbx
    0x276ebfe: call   1e4eba0 <GameCore::Cache::AI::GrandStrategic::GetRecommendedCivics() const@plt>
    0x276ec03: mov    r15,rax
    0x276ec06: mov    rdi,r14
    0x276ec09: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ec0e: xor    edx,edx
    0x276ec10: mov    rdi,r12
    0x276ec13: mov    esi,eax
    0x276ec15: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276ec1a: mov    rdi,r14
    0x276ec1d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ec22: test   eax,eax
    0x276ec24: je     276ecbb
    0x276ec2a: xor    ebx,ebx
    0x276ec2c: lea    r13,[rip+0x79ab49]        # 2f0977c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x15c>
    0x276ec33: lea    rbp,[rip+0x79ab4c]        # 2f09786 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x166>
    0x276ec3a: nop    WORD PTR [rax+rax*1+0x0]
    0x276ec40: xor    esi,esi
    0x276ec42: mov    edx,0x2
    0x276ec47: mov    rdi,r12
    0x276ec4a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276ec4f: mov    rdi,r15
    0x276ec52: mov    rsi,rbx
    0x276ec55: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ec5a: mov    esi,DWORD PTR [rax]
    0x276ec5c: mov    rdi,r12
    0x276ec5f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276ec64: mov    esi,0xfffffffe
    0x276ec69: mov    rdi,r12
    0x276ec6c: mov    rdx,r13
    0x276ec6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276ec74: mov    rsi,rbx
    0x276ec77: lea    rbx,[rbx+0x1]
    0x276ec7b: mov    rdi,r14
    0x276ec7e: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ec83: mov    esi,DWORD PTR [rax]
    0x276ec85: mov    rdi,r12
    0x276ec88: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276ec8d: mov    esi,0xfffffffe
    0x276ec92: mov    rdi,r12
    0x276ec95: mov    rdx,rbp
    0x276ec98: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276ec9d: mov    esi,0xfffffffe
    0x276eca2: mov    rdi,r12
    0x276eca5: mov    edx,ebx
    0x276eca7: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276ecac: mov    rdi,r14
    0x276ecaf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ecb4: mov    eax,eax
    0x276ecb6: cmp    rbx,rax
    0x276ecb9: jb     276ec40
    0x276ecbb: mov    eax,0x1
    0x276ecc0: add    rsp,0x8
    0x276ecc4: pop    rbx
    0x276ecc5: pop    r12
    0x276ecc7: pop    r13
    0x276ecc9: pop    r14
    0x276eccb: pop    r15
    0x276eccd: pop    rbp
    0x276ecce: ret
    */
    throw "TODO: reconstruct 0x276ebd0";
}
// XP2 pending 0x276ecd0
int32 GameCore::Cache::Lua::IAiGrandStrategic::lGetTechRecommendations(lua_State * L) {
    /* XP2 assembly
    0x276ecd0: push   rbp
    0x276ecd1: push   r15
    0x276ecd3: push   r14
    0x276ecd5: push   r13
    0x276ecd7: push   r12
    0x276ecd9: push   rbx
    0x276ecda: push   rax
    0x276ecdb: mov    r12,rdi
    0x276ecde: mov    esi,0x1
    0x276ece3: mov    edx,0x1
    0x276ece8: call   1e1aa90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::GetInstance(lua_State*, int, bool)@plt>
    0x276eced: mov    rbx,rax
    0x276ecf0: mov    rdi,rbx
    0x276ecf3: call   1e9ed20 <GameCore::Cache::AI::GrandStrategic::GetRecommendedTechScores() const@plt>
    0x276ecf8: mov    r14,rax
    0x276ecfb: mov    rdi,rbx
    0x276ecfe: call   1ea43a0 <GameCore::Cache::AI::GrandStrategic::GetRecommendedTechs() const@plt>
    0x276ed03: mov    r15,rax
    0x276ed06: mov    rdi,r14
    0x276ed09: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ed0e: xor    edx,edx
    0x276ed10: mov    rdi,r12
    0x276ed13: mov    esi,eax
    0x276ed15: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276ed1a: mov    rdi,r14
    0x276ed1d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ed22: test   eax,eax
    0x276ed24: je     276edbb
    0x276ed2a: xor    ebx,ebx
    0x276ed2c: lea    r13,[rip+0x79aa5e]        # 2f09791 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x171>
    0x276ed33: lea    rbp,[rip+0x79aa60]        # 2f0979a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>+0x17a>
    0x276ed3a: nop    WORD PTR [rax+rax*1+0x0]
    0x276ed40: xor    esi,esi
    0x276ed42: mov    edx,0x2
    0x276ed47: mov    rdi,r12
    0x276ed4a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276ed4f: mov    rdi,r15
    0x276ed52: mov    rsi,rbx
    0x276ed55: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ed5a: mov    esi,DWORD PTR [rax]
    0x276ed5c: mov    rdi,r12
    0x276ed5f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276ed64: mov    esi,0xfffffffe
    0x276ed69: mov    rdi,r12
    0x276ed6c: mov    rdx,r13
    0x276ed6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276ed74: mov    rsi,rbx
    0x276ed77: lea    rbx,[rbx+0x1]
    0x276ed7b: mov    rdi,r14
    0x276ed7e: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ed83: mov    esi,DWORD PTR [rax]
    0x276ed85: mov    rdi,r12
    0x276ed88: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276ed8d: mov    esi,0xfffffffe
    0x276ed92: mov    rdi,r12
    0x276ed95: mov    rdx,rbp
    0x276ed98: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276ed9d: mov    esi,0xfffffffe
    0x276eda2: mov    rdi,r12
    0x276eda5: mov    edx,ebx
    0x276eda7: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276edac: mov    rdi,r14
    0x276edaf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276edb4: mov    eax,eax
    0x276edb6: cmp    rbx,rax
    0x276edb9: jb     276ed40
    0x276edbb: mov    eax,0x1
    0x276edc0: add    rsp,0x8
    0x276edc4: pop    rbx
    0x276edc5: pop    r12
    0x276edc7: pop    r13
    0x276edc9: pop    r14
    0x276edcb: pop    r15
    0x276edcd: pop    rbp
    0x276edce: ret
    */
    throw "TODO: reconstruct 0x276ecd0";
}
#endif // XP2 scaffold
