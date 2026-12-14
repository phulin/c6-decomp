
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamagedUnit
// XP2 pending 0x2245d10
GameCore::Definition::RandomEvent_DamagedUnit::RandomEvent_DamagedUnit() {
    /* XP2 assembly
    0x2245d10: push   r15
    0x2245d12: push   r14
    0x2245d14: push   rbx
    0x2245d15: mov    rbx,rdi
    0x2245d18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245d1d: mov    rax,QWORD PTR [rip+0x18c574c]        # 3b0b470 <vtable for GameCore::Definition::RandomEvent_DamagedUnit+0xe4748>
    0x2245d24: add    rax,0x10
    0x2245d28: mov    QWORD PTR [rbx],rax
    0x2245d2b: lea    r14,[rbx+0x20]
    0x2245d2f: mov    rdi,r14
    0x2245d32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245d37: lea    rdi,[rbx+0x28]
    0x2245d3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245d40: pop    rbx
    0x2245d41: pop    r14
    0x2245d43: pop    r15
    0x2245d45: ret
    0x2245d46: mov    r15,rax
    0x2245d49: mov    rdi,r14
    0x2245d4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245d51: jmp    2245d56
    0x2245d53: mov    r15,rax
    0x2245d56: mov    rdi,rbx
    0x2245d59: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245d5e: mov    rdi,r15
    0x2245d61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245d10";
}
// XP2 pending 0x227f5e0
GameCore::Definition::RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() {
    /* XP2 assembly
    0x227f5e0: push   rbx
    0x227f5e1: mov    rbx,rdi
    0x227f5e4: mov    rax,QWORD PTR [rip+0x188be85]        # 3b0b470 <vtable for GameCore::Definition::RandomEvent_DamagedUnit+0xe4748>
    0x227f5eb: add    rax,0x10
    0x227f5ef: mov    QWORD PTR [rbx],rax
    0x227f5f2: lea    rdi,[rbx+0x28]
    0x227f5f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5fb: lea    rdi,[rbx+0x20]
    0x227f5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f604: mov    rdi,rbx
    0x227f607: pop    rbx
    0x227f608: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f5e0";
}
// XP2 pending 0x227f610
GameCore::Definition::RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() {
    /* XP2 assembly
    0x227f610: push   rbx
    0x227f611: mov    rbx,rdi
    0x227f614: call   1e6d400 <GameCore::Definition::RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit()@plt>
    0x227f619: mov    rdi,rbx
    0x227f61c: pop    rbx
    0x227f61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f610";
}
// XP2 pending 0x2245d70
void GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245d70: mov    DWORD PTR [rdi+0x10],esi
    0x2245d73: ret
    */
    throw "TODO: reconstruct 0x2245d70";
}
// XP2 pending 0x22f9340
void GameCore::Definition::RandomEvent_DamagedUnit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9340: mov    DWORD PTR [rdi+0x14],esi
    0x22f9343: ret
    */
    throw "TODO: reconstruct 0x22f9340";
}
// XP2 pending 0x2208fb0
void GameCore::Definition::RandomEvent_DamagedUnit::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2208fb0: push   r14
    0x2208fb2: push   rbx
    0x2208fb3: push   rax
    0x2208fb4: mov    rbx,rsi
    0x2208fb7: mov    r14,rdi
    0x2208fba: lea    rdi,[r14+0x20]
    0x2208fbe: test   rbx,rbx
    0x2208fc1: je     2208fd5
    0x2208fc3: mov    rsi,rbx
    0x2208fc6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2208fcb: mov    rdi,rbx
    0x2208fce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208fd3: jmp    2208fdc
    0x2208fd5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2208fda: xor    eax,eax
    0x2208fdc: mov    DWORD PTR [r14+0x18],eax
    0x2208fe0: add    rsp,0x8
    0x2208fe4: pop    rbx
    0x2208fe5: pop    r14
    0x2208fe7: ret
    */
    throw "TODO: reconstruct 0x2208fb0";
}
// XP2 pending 0x2208ff0
void GameCore::Definition::RandomEvent_DamagedUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x2208ff0: push   r14
    0x2208ff2: push   rbx
    0x2208ff3: push   rax
    0x2208ff4: mov    rbx,rsi
    0x2208ff7: mov    r14,rdi
    0x2208ffa: lea    rdi,[r14+0x28]
    0x2208ffe: test   rbx,rbx
    0x2209001: je     2209015
    0x2209003: mov    rsi,rbx
    0x2209006: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220900b: mov    rdi,rbx
    0x220900e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209013: jmp    220901c
    0x2209015: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220901a: xor    eax,eax
    0x220901c: mov    DWORD PTR [r14+0x1c],eax
    0x2209020: add    rsp,0x8
    0x2209024: pop    rbx
    0x2209025: pop    r14
    0x2209027: ret
    */
    throw "TODO: reconstruct 0x2208ff0";
}
// XP2 pending 0x231da50
void GameCore::Definition::RandomEvent_DamagedUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da50: ret
    */
    throw "TODO: reconstruct 0x231da50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder
// XP2 pending 0x2209030
GameCore::Definition::RandomEvent_DamagedUnit * GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209030: push   r14
    0x2209032: push   rbx
    0x2209033: push   rax
    0x2209034: mov    r14,rdi
    0x2209037: mov    edi,0x30
    0x220903c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209041: mov    rbx,rax
    0x2209044: xorps  xmm0,xmm0
    0x2209047: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220904b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220904f: movaps XMMWORD PTR [rbx],xmm0
    0x2209052: mov    rdi,rbx
    0x2209055: call   1e13870 <GameCore::Definition::RandomEvent_DamagedUnit::RandomEvent_DamagedUnit()@plt>
    0x220905a: mov    rax,QWORD PTR [r14]
    0x220905d: xor    esi,esi
    0x220905f: mov    rdi,r14
    0x2209062: call   QWORD PTR [rax+0xf8]
    0x2209068: mov    rdi,rbx
    0x220906b: mov    esi,eax
    0x220906d: call   1eb9ad0 <GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int)@plt>
    0x2209072: mov    rax,QWORD PTR [r14]
    0x2209075: mov    esi,0x1
    0x220907a: mov    rdi,r14
    0x220907d: call   QWORD PTR [rax+0xe8]
    0x2209083: mov    rdi,rbx
    0x2209086: mov    rsi,rax
    0x2209089: call   1e00cf0 <GameCore::Definition::RandomEvent_DamagedUnit::SetRandomEventType(char const*)@plt>
    0x220908e: mov    rax,QWORD PTR [r14]
    0x2209091: mov    esi,0x2
    0x2209096: mov    rdi,r14
    0x2209099: call   QWORD PTR [rax+0xe8]
    0x220909f: mov    rdi,rbx
    0x22090a2: mov    rsi,rax
    0x22090a5: call   1e49610 <GameCore::Definition::RandomEvent_DamagedUnit::SetUnitType(char const*)@plt>
    0x22090aa: mov    rax,rbx
    0x22090ad: add    rsp,0x8
    0x22090b1: pop    rbx
    0x22090b2: pop    r14
    0x22090b4: ret
    0x22090b5: mov    r14,rax
    0x22090b8: mov    rdi,rbx
    0x22090bb: call   1e79f60 <operator delete(void*)@plt>
    0x22090c0: mov    rdi,r14
    0x22090c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209030";
}
// XP2 pending 0x22090d0
const char * GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22090d0: lea    rax,[rip+0xc36e6d]        # 2e3ff44 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa324>
    0x22090d7: ret
    */
    throw "TODO: reconstruct 0x22090d0";
}
// XP2 pending 0x22090e0
const char * GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22090e0: lea    rax,[rip+0xc36e8b]        # 2e3ff72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa352>
    0x22090e7: ret
    */
    throw "TODO: reconstruct 0x22090e0";
}
#endif // XP2 scaffold
