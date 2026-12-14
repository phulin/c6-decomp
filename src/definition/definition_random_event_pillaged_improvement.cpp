
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedImprovement
// XP2 pending 0x22460b0
GameCore::Definition::RandomEvent_PillagedImprovement::RandomEvent_PillagedImprovement() {
    /* XP2 assembly
    0x22460b0: push   r15
    0x22460b2: push   r14
    0x22460b4: push   rbx
    0x22460b5: mov    rbx,rdi
    0x22460b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22460bd: mov    rax,QWORD PTR [rip+0x18c8a34]        # 3b0eaf8 <vtable for GameCore::Definition::RandomEvent_PillagedImprovement+0xe7c10>
    0x22460c4: add    rax,0x10
    0x22460c8: mov    QWORD PTR [rbx],rax
    0x22460cb: lea    r14,[rbx+0x18]
    0x22460cf: mov    rdi,r14
    0x22460d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22460d7: lea    rdi,[rbx+0x20]
    0x22460db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22460e0: pop    rbx
    0x22460e1: pop    r14
    0x22460e3: pop    r15
    0x22460e5: ret
    0x22460e6: mov    r15,rax
    0x22460e9: mov    rdi,r14
    0x22460ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22460f1: jmp    22460f6
    0x22460f3: mov    r15,rax
    0x22460f6: mov    rdi,rbx
    0x22460f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22460fe: mov    rdi,r15
    0x2246101: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22460b0";
}
// XP2 pending 0x227f820
GameCore::Definition::RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement() {
    /* XP2 assembly
    0x227f820: push   rbx
    0x227f821: mov    rbx,rdi
    0x227f824: mov    rax,QWORD PTR [rip+0x188f2cd]        # 3b0eaf8 <vtable for GameCore::Definition::RandomEvent_PillagedImprovement+0xe7c10>
    0x227f82b: add    rax,0x10
    0x227f82f: mov    QWORD PTR [rbx],rax
    0x227f832: lea    rdi,[rbx+0x20]
    0x227f836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f83b: lea    rdi,[rbx+0x18]
    0x227f83f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f844: mov    rdi,rbx
    0x227f847: pop    rbx
    0x227f848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f820";
}
// XP2 pending 0x227f850
GameCore::Definition::RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement() {
    /* XP2 assembly
    0x227f850: push   rbx
    0x227f851: mov    rbx,rdi
    0x227f854: call   1ed4890 <GameCore::Definition::RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement()@plt>
    0x227f859: mov    rdi,rbx
    0x227f85c: pop    rbx
    0x227f85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f850";
}
// XP2 pending 0x229cfc0
int32 GameCore::Definition::RandomEvent_PillagedImprovement::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229cfc0: mov    eax,DWORD PTR [rdi+0x10]
    0x229cfc3: ret
    */
    throw "TODO: reconstruct 0x229cfc0";
}
// XP2 pending 0x2246110
void GameCore::Definition::RandomEvent_PillagedImprovement::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2246110: mov    DWORD PTR [rdi+0x10],esi
    0x2246113: ret
    */
    throw "TODO: reconstruct 0x2246110";
}
// XP2 pending 0x22fa840
void GameCore::Definition::RandomEvent_PillagedImprovement::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fa840: mov    DWORD PTR [rdi+0x14],esi
    0x22fa843: ret
    */
    throw "TODO: reconstruct 0x22fa840";
}
// XP2 pending 0x2209a40
void GameCore::Definition::RandomEvent_PillagedImprovement::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2209a40: add    rdi,0x18
    0x2209a44: test   rsi,rsi
    0x2209a47: je     2209a4e
    0x2209a49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209a4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2209a40";
}
// XP2 pending 0x2209a60
void GameCore::Definition::RandomEvent_PillagedImprovement::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209a60: add    rdi,0x20
    0x2209a64: test   rsi,rsi
    0x2209a67: je     2209a6e
    0x2209a69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209a6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2209a60";
}
// XP2 pending 0x231dba0
void GameCore::Definition::RandomEvent_PillagedImprovement::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dba0: ret
    */
    throw "TODO: reconstruct 0x231dba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder
// XP2 pending 0x2209a80
GameCore::Definition::RandomEvent_PillagedImprovement * GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209a80: push   r14
    0x2209a82: push   rbx
    0x2209a83: push   rax
    0x2209a84: mov    r14,rdi
    0x2209a87: mov    edi,0x28
    0x2209a8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209a91: mov    rbx,rax
    0x2209a94: xorps  xmm0,xmm0
    0x2209a97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2209a9b: movaps XMMWORD PTR [rbx],xmm0
    0x2209a9e: mov    QWORD PTR [rbx+0x20],0x0
    0x2209aa6: mov    rdi,rbx
    0x2209aa9: call   1f21820 <GameCore::Definition::RandomEvent_PillagedImprovement::RandomEvent_PillagedImprovement()@plt>
    0x2209aae: mov    rax,QWORD PTR [r14]
    0x2209ab1: xor    esi,esi
    0x2209ab3: mov    rdi,r14
    0x2209ab6: call   QWORD PTR [rax+0xf8]
    0x2209abc: mov    rdi,rbx
    0x2209abf: mov    esi,eax
    0x2209ac1: call   1e79e10 <GameCore::Definition::RandomEvent_PillagedImprovement::SetDatabaseRowId(int)@plt>
    0x2209ac6: mov    rax,QWORD PTR [r14]
    0x2209ac9: mov    esi,0x1
    0x2209ace: mov    rdi,r14
    0x2209ad1: call   QWORD PTR [rax+0xe8]
    0x2209ad7: mov    rdi,rbx
    0x2209ada: mov    rsi,rax
    0x2209add: call   1e2a7f0 <GameCore::Definition::RandomEvent_PillagedImprovement::SetImprovementType(char const*)@plt>
    0x2209ae2: mov    rax,QWORD PTR [r14]
    0x2209ae5: mov    esi,0x2
    0x2209aea: mov    rdi,r14
    0x2209aed: call   QWORD PTR [rax+0xe8]
    0x2209af3: mov    rdi,rbx
    0x2209af6: mov    rsi,rax
    0x2209af9: call   1f0f2e0 <GameCore::Definition::RandomEvent_PillagedImprovement::SetRandomEventType(char const*)@plt>
    0x2209afe: mov    rax,rbx
    0x2209b01: add    rsp,0x8
    0x2209b05: pop    rbx
    0x2209b06: pop    r14
    0x2209b08: ret
    0x2209b09: mov    r14,rax
    0x2209b0c: mov    rdi,rbx
    0x2209b0f: call   1e79f60 <operator delete(void*)@plt>
    0x2209b14: mov    rdi,r14
    0x2209b17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209a80";
}
// XP2 pending 0x2209b20
const char * GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209b20: lea    rax,[rip+0xc3683f]        # 2e40366 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa746>
    0x2209b27: ret
    */
    throw "TODO: reconstruct 0x2209b20";
}
// XP2 pending 0x2209b30
const char * GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209b30: lea    rax,[rip+0xc36865]        # 2e4039c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa77c>
    0x2209b37: ret
    */
    throw "TODO: reconstruct 0x2209b30";
}
#endif // XP2 scaffold
