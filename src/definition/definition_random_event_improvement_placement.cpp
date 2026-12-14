
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_ImprovementPlacement
// XP2 pending 0x2245e70
GameCore::Definition::RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement() {
    /* XP2 assembly
    0x2245e70: push   r15
    0x2245e72: push   r14
    0x2245e74: push   rbx
    0x2245e75: mov    rbx,rdi
    0x2245e78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245e7d: mov    rax,QWORD PTR [rip+0x18c8264]        # 3b0e0e8 <vtable for GameCore::Definition::RandomEvent_ImprovementPlacement+0xe7300>
    0x2245e84: add    rax,0x10
    0x2245e88: mov    QWORD PTR [rbx],rax
    0x2245e8b: lea    r14,[rbx+0x20]
    0x2245e8f: mov    rdi,r14
    0x2245e92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e97: lea    rdi,[rbx+0x28]
    0x2245e9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245ea0: pop    rbx
    0x2245ea1: pop    r14
    0x2245ea3: pop    r15
    0x2245ea5: ret
    0x2245ea6: mov    r15,rax
    0x2245ea9: mov    rdi,r14
    0x2245eac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245eb1: jmp    2245eb6
    0x2245eb3: mov    r15,rax
    0x2245eb6: mov    rdi,rbx
    0x2245eb9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245ebe: mov    rdi,r15
    0x2245ec1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245e70";
}
// XP2 pending 0x227f6d0
GameCore::Definition::RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() {
    /* XP2 assembly
    0x227f6d0: push   rbx
    0x227f6d1: mov    rbx,rdi
    0x227f6d4: mov    rax,QWORD PTR [rip+0x188ea0d]        # 3b0e0e8 <vtable for GameCore::Definition::RandomEvent_ImprovementPlacement+0xe7300>
    0x227f6db: add    rax,0x10
    0x227f6df: mov    QWORD PTR [rbx],rax
    0x227f6e2: lea    rdi,[rbx+0x28]
    0x227f6e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6eb: lea    rdi,[rbx+0x20]
    0x227f6ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6f4: mov    rdi,rbx
    0x227f6f7: pop    rbx
    0x227f6f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f6d0";
}
// XP2 pending 0x227f700
GameCore::Definition::RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() {
    /* XP2 assembly
    0x227f700: push   rbx
    0x227f701: mov    rbx,rdi
    0x227f704: call   1fb2570 <GameCore::Definition::RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement()@plt>
    0x227f709: mov    rdi,rbx
    0x227f70c: pop    rbx
    0x227f70d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f700";
}
// XP2 pending 0x2245ed0
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245ed0: mov    DWORD PTR [rdi+0x10],esi
    0x2245ed3: ret
    */
    throw "TODO: reconstruct 0x2245ed0";
}
// XP2 pending 0x22f9c40
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9c40: mov    DWORD PTR [rdi+0x14],esi
    0x22f9c43: ret
    */
    throw "TODO: reconstruct 0x22f9c40";
}
// XP2 pending 0x2209390
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2209390: push   r14
    0x2209392: push   rbx
    0x2209393: push   rax
    0x2209394: mov    rbx,rsi
    0x2209397: mov    r14,rdi
    0x220939a: lea    rdi,[r14+0x20]
    0x220939e: test   rbx,rbx
    0x22093a1: je     22093b5
    0x22093a3: mov    rsi,rbx
    0x22093a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22093ab: mov    rdi,rbx
    0x22093ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22093b3: jmp    22093bc
    0x22093b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22093ba: xor    eax,eax
    0x22093bc: mov    DWORD PTR [r14+0x18],eax
    0x22093c0: add    rsp,0x8
    0x22093c4: pop    rbx
    0x22093c5: pop    r14
    0x22093c7: ret
    */
    throw "TODO: reconstruct 0x2209390";
}
// XP2 pending 0x22093d0
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x22093d0: push   r14
    0x22093d2: push   rbx
    0x22093d3: push   rax
    0x22093d4: mov    rbx,rsi
    0x22093d7: mov    r14,rdi
    0x22093da: lea    rdi,[r14+0x28]
    0x22093de: test   rbx,rbx
    0x22093e1: je     22093f5
    0x22093e3: mov    rsi,rbx
    0x22093e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22093eb: mov    rdi,rbx
    0x22093ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22093f3: jmp    22093fc
    0x22093f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22093fa: xor    eax,eax
    0x22093fc: mov    DWORD PTR [r14+0x1c],eax
    0x2209400: add    rsp,0x8
    0x2209404: pop    rbx
    0x2209405: pop    r14
    0x2209407: ret
    */
    throw "TODO: reconstruct 0x22093d0";
}
// XP2 pending 0x231dae0
void GameCore::Definition::RandomEvent_ImprovementPlacement::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dae0: ret
    */
    throw "TODO: reconstruct 0x231dae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder
// XP2 pending 0x2209410
GameCore::Definition::RandomEvent_ImprovementPlacement * GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209410: push   r14
    0x2209412: push   rbx
    0x2209413: push   rax
    0x2209414: mov    r14,rdi
    0x2209417: mov    edi,0x30
    0x220941c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209421: mov    rbx,rax
    0x2209424: xorps  xmm0,xmm0
    0x2209427: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220942b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220942f: movaps XMMWORD PTR [rbx],xmm0
    0x2209432: mov    rdi,rbx
    0x2209435: call   1eba210 <GameCore::Definition::RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement()@plt>
    0x220943a: mov    rax,QWORD PTR [r14]
    0x220943d: xor    esi,esi
    0x220943f: mov    rdi,r14
    0x2209442: call   QWORD PTR [rax+0xf8]
    0x2209448: mov    rdi,rbx
    0x220944b: mov    esi,eax
    0x220944d: call   1f00310 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int)@plt>
    0x2209452: mov    rax,QWORD PTR [r14]
    0x2209455: mov    esi,0x1
    0x220945a: mov    rdi,r14
    0x220945d: call   QWORD PTR [rax+0xe8]
    0x2209463: mov    rdi,rbx
    0x2209466: mov    rsi,rax
    0x2209469: call   1ea8870 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetImprovementType(char const*)@plt>
    0x220946e: mov    rax,QWORD PTR [r14]
    0x2209471: mov    esi,0x2
    0x2209476: mov    rdi,r14
    0x2209479: call   QWORD PTR [rax+0xe8]
    0x220947f: mov    rdi,rbx
    0x2209482: mov    rsi,rax
    0x2209485: call   1f97ad0 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetRandomEventType(char const*)@plt>
    0x220948a: mov    rax,rbx
    0x220948d: add    rsp,0x8
    0x2209491: pop    rbx
    0x2209492: pop    r14
    0x2209494: ret
    0x2209495: mov    r14,rax
    0x2209498: mov    rdi,rbx
    0x220949b: call   1e79f60 <operator delete(void*)@plt>
    0x22094a0: mov    rdi,r14
    0x22094a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209410";
}
// XP2 pending 0x22094b0
const char * GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22094b0: lea    rax,[rip+0xc36c2d]        # 2e400e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa4c4>
    0x22094b7: ret
    */
    throw "TODO: reconstruct 0x22094b0";
}
// XP2 pending 0x22094c0
const char * GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22094c0: lea    rax,[rip+0xc36c55]        # 2e4011c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa4fc>
    0x22094c7: ret
    */
    throw "TODO: reconstruct 0x22094c0";
}
#endif // XP2 scaffold
