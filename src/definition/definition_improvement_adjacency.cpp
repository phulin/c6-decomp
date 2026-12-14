
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_Adjacency
// XP2 pending 0x223b7b0
GameCore::Definition::Improvement_Adjacency::Improvement_Adjacency() {
    /* XP2 assembly
    0x223b7b0: push   r15
    0x223b7b2: push   r14
    0x223b7b4: push   rbx
    0x223b7b5: mov    rbx,rdi
    0x223b7b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223b7bd: mov    rax,QWORD PTR [rip+0x18de72c]        # 3b19ef0 <vtable for GameCore::Definition::Improvement_Adjacency+0xf44c8>
    0x223b7c4: add    rax,0x10
    0x223b7c8: mov    QWORD PTR [rbx],rax
    0x223b7cb: lea    r14,[rbx+0x18]
    0x223b7cf: mov    rdi,r14
    0x223b7d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b7d7: lea    rdi,[rbx+0x20]
    0x223b7db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b7e0: pop    rbx
    0x223b7e1: pop    r14
    0x223b7e3: pop    r15
    0x223b7e5: ret
    0x223b7e6: mov    r15,rax
    0x223b7e9: mov    rdi,r14
    0x223b7ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b7f1: jmp    223b7f6
    0x223b7f3: mov    r15,rax
    0x223b7f6: mov    rdi,rbx
    0x223b7f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223b7fe: mov    rdi,r15
    0x223b801: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b7b0";
}
// XP2 pending 0x227d620
GameCore::Definition::Improvement_Adjacency::~Improvement_Adjacency() {
    /* XP2 assembly
    0x227d620: push   rbx
    0x227d621: mov    rbx,rdi
    0x227d624: mov    rax,QWORD PTR [rip+0x189c8c5]        # 3b19ef0 <vtable for GameCore::Definition::Improvement_Adjacency+0xf44c8>
    0x227d62b: add    rax,0x10
    0x227d62f: mov    QWORD PTR [rbx],rax
    0x227d632: lea    rdi,[rbx+0x20]
    0x227d636: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d63b: lea    rdi,[rbx+0x18]
    0x227d63f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d644: mov    rdi,rbx
    0x227d647: pop    rbx
    0x227d648: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d620";
}
// XP2 pending 0x227d650
GameCore::Definition::Improvement_Adjacency::~Improvement_Adjacency() {
    /* XP2 assembly
    0x227d650: push   rbx
    0x227d651: mov    rbx,rdi
    0x227d654: call   1ee88f0 <GameCore::Definition::Improvement_Adjacency::~Improvement_Adjacency()@plt>
    0x227d659: mov    rdi,rbx
    0x227d65c: pop    rbx
    0x227d65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d650";
}
// XP2 pending 0x2296d30
int32 GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2296d33: ret
    */
    throw "TODO: reconstruct 0x2296d30";
}
// XP2 pending 0x223b810
void GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223b810: mov    DWORD PTR [rdi+0x10],esi
    0x223b813: ret
    */
    throw "TODO: reconstruct 0x223b810";
}
// XP2 pending 0x22de090
void GameCore::Definition::Improvement_Adjacency::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22de090: mov    DWORD PTR [rdi+0x14],esi
    0x22de093: ret
    */
    throw "TODO: reconstruct 0x22de090";
}
// XP2 pending 0x21ffc60
void GameCore::Definition::Improvement_Adjacency::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21ffc60: add    rdi,0x18
    0x21ffc64: test   rsi,rsi
    0x21ffc67: je     21ffc6e
    0x21ffc69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffc6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ffc60";
}
// XP2 pending 0x21ffc80
void GameCore::Definition::Improvement_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21ffc80: add    rdi,0x20
    0x21ffc84: test   rsi,rsi
    0x21ffc87: je     21ffc8e
    0x21ffc89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffc8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ffc80";
}
// XP2 pending 0x2298a20
void GameCore::Definition::Improvement_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x2298a20: mov    QWORD PTR [rdi+0x28],rsi
    0x2298a24: ret
    */
    throw "TODO: reconstruct 0x2298a20";
}
// XP2 pending 0x231ca60
void GameCore::Definition::Improvement_Adjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca60: ret
    */
    throw "TODO: reconstruct 0x231ca60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_AdjacencyCollectionBuilder
// XP2 pending 0x21ffca0
GameCore::Definition::Improvement_Adjacency * GameCore::Definition::Improvement_AdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ffca0: push   r14
    0x21ffca2: push   rbx
    0x21ffca3: push   rax
    0x21ffca4: mov    r14,rdi
    0x21ffca7: mov    edi,0x30
    0x21ffcac: call   1e72570 <operator new(unsigned long)@plt>
    0x21ffcb1: mov    rbx,rax
    0x21ffcb4: xorps  xmm0,xmm0
    0x21ffcb7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ffcbb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ffcbf: movaps XMMWORD PTR [rbx],xmm0
    0x21ffcc2: mov    rdi,rbx
    0x21ffcc5: call   1e66f60 <GameCore::Definition::Improvement_Adjacency::Improvement_Adjacency()@plt>
    0x21ffcca: mov    rax,QWORD PTR [r14]
    0x21ffccd: xor    esi,esi
    0x21ffccf: mov    rdi,r14
    0x21ffcd2: call   QWORD PTR [rax+0xf8]
    0x21ffcd8: mov    rdi,rbx
    0x21ffcdb: mov    esi,eax
    0x21ffcdd: call   1f272b0 <GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int)@plt>
    0x21ffce2: mov    rax,QWORD PTR [r14]
    0x21ffce5: mov    esi,0x1
    0x21ffcea: mov    rdi,r14
    0x21ffced: call   QWORD PTR [rax+0xe8]
    0x21ffcf3: mov    rdi,rbx
    0x21ffcf6: mov    rsi,rax
    0x21ffcf9: call   1ea8b50 <GameCore::Definition::Improvement_Adjacency::SetImprovementType(char const*)@plt>
    0x21ffcfe: mov    rax,QWORD PTR [r14]
    0x21ffd01: mov    esi,0x2
    0x21ffd06: mov    rdi,r14
    0x21ffd09: call   QWORD PTR [rax+0xe8]
    0x21ffd0f: mov    rdi,rbx
    0x21ffd12: mov    rsi,rax
    0x21ffd15: call   1e991e0 <GameCore::Definition::Improvement_Adjacency::SetYieldChangeId(char const*)@plt>
    0x21ffd1a: mov    rax,rbx
    0x21ffd1d: add    rsp,0x8
    0x21ffd21: pop    rbx
    0x21ffd22: pop    r14
    0x21ffd24: ret
    0x21ffd25: mov    r14,rax
    0x21ffd28: mov    rdi,rbx
    0x21ffd2b: call   1e79f60 <operator delete(void*)@plt>
    0x21ffd30: mov    rdi,r14
    0x21ffd33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ffca0";
}
// XP2 pending 0x21ffd40
const char * GameCore::Definition::Improvement_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ffd40: lea    rax,[rip+0xc3d361]        # 2e3d0a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7488>
    0x21ffd47: ret
    */
    throw "TODO: reconstruct 0x21ffd40";
}
// XP2 pending 0x21ffd50
const char * GameCore::Definition::Improvement_AdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ffd50: lea    rax,[rip+0xc3d37e]        # 2e3d0d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x74b5>
    0x21ffd57: ret
    */
    throw "TODO: reconstruct 0x21ffd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder
// XP2 pending 0x22989e0
const char * GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22989e0: lea    rax,[rip+0xbb6e20]        # 2e4f807 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19be7>
    0x22989e7: ret
    */
    throw "TODO: reconstruct 0x22989e0";
}
// XP2 pending 0x2298a10
void GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Adjacency * improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x2298a10: jmp    1e8a3e0 <GameCore::Definition::Improvement_Adjacency::SetYieldChangeReference(GameCore::Definition::Adjacency_YieldChange const*)@plt>
    */
    throw "TODO: reconstruct 0x2298a10";
}
#endif // XP2 scaffold
