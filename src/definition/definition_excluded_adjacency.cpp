
#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacency
// XP2 pending 0x2232fb0
GameCore::Definition::ExcludedAdjacency::ExcludedAdjacency() {
    /* XP2 assembly
    0x2232fb0: push   r15
    0x2232fb2: push   r14
    0x2232fb4: push   rbx
    0x2232fb5: mov    rbx,rdi
    0x2232fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232fbd: mov    rax,QWORD PTR [rip+0x18d649c]        # 3b09460 <vtable for GameCore::Definition::ExcludedAdjacency+0xe4778>
    0x2232fc4: add    rax,0x10
    0x2232fc8: mov    QWORD PTR [rbx],rax
    0x2232fcb: lea    r14,[rbx+0x18]
    0x2232fcf: mov    rdi,r14
    0x2232fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232fd7: lea    rdi,[rbx+0x20]
    0x2232fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232fe0: pop    rbx
    0x2232fe1: pop    r14
    0x2232fe3: pop    r15
    0x2232fe5: ret
    0x2232fe6: mov    r15,rax
    0x2232fe9: mov    rdi,r14
    0x2232fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2232ff1: jmp    2232ff6
    0x2232ff3: mov    r15,rax
    0x2232ff6: mov    rdi,rbx
    0x2232ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232ffe: mov    rdi,r15
    0x2233001: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232fb0";
}
// XP2 pending 0x227bb00
GameCore::Definition::ExcludedAdjacency::~ExcludedAdjacency() {
    /* XP2 assembly
    0x227bb00: push   rbx
    0x227bb01: mov    rbx,rdi
    0x227bb04: mov    rax,QWORD PTR [rip+0x188d955]        # 3b09460 <vtable for GameCore::Definition::ExcludedAdjacency+0xe4778>
    0x227bb0b: add    rax,0x10
    0x227bb0f: mov    QWORD PTR [rbx],rax
    0x227bb12: lea    rdi,[rbx+0x20]
    0x227bb16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb1b: lea    rdi,[rbx+0x18]
    0x227bb1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb24: mov    rdi,rbx
    0x227bb27: pop    rbx
    0x227bb28: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bb00";
}
// XP2 pending 0x227bb30
GameCore::Definition::ExcludedAdjacency::~ExcludedAdjacency() {
    /* XP2 assembly
    0x227bb30: push   rbx
    0x227bb31: mov    rbx,rdi
    0x227bb34: call   1e75290 <GameCore::Definition::ExcludedAdjacency::~ExcludedAdjacency()@plt>
    0x227bb39: mov    rdi,rbx
    0x227bb3c: pop    rbx
    0x227bb3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bb30";
}
// XP2 pending 0x2292820
int32 GameCore::Definition::ExcludedAdjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292820: mov    eax,DWORD PTR [rdi+0x10]
    0x2292823: ret
    */
    throw "TODO: reconstruct 0x2292820";
}
// XP2 pending 0x2233010
void GameCore::Definition::ExcludedAdjacency::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2233010: mov    DWORD PTR [rdi+0x10],esi
    0x2233013: ret
    */
    throw "TODO: reconstruct 0x2233010";
}
// XP2 pending 0x22c9ce0
void GameCore::Definition::ExcludedAdjacency::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c9ce0: mov    DWORD PTR [rdi+0x14],esi
    0x22c9ce3: ret
    */
    throw "TODO: reconstruct 0x22c9ce0";
}
// XP2 pending 0x21f82f0
void GameCore::Definition::ExcludedAdjacency::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f82f0: add    rdi,0x18
    0x21f82f4: test   rsi,rsi
    0x21f82f7: je     21f82fe
    0x21f82f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f82fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f82f0";
}
// XP2 pending 0x21f8310
void GameCore::Definition::ExcludedAdjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21f8310: add    rdi,0x20
    0x21f8314: test   rsi,rsi
    0x21f8317: je     21f831e
    0x21f8319: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f831e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8310";
}
// XP2 pending 0x2292840
void GameCore::Definition::ExcludedAdjacency::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292840: mov    QWORD PTR [rdi+0x28],rsi
    0x2292844: ret
    */
    throw "TODO: reconstruct 0x2292840";
}
// XP2 pending 0x231be90
void GameCore::Definition::ExcludedAdjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231be90: ret
    */
    throw "TODO: reconstruct 0x231be90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacencyCollectionBuilder
// XP2 pending 0x21f8330
GameCore::Definition::ExcludedAdjacency * GameCore::Definition::ExcludedAdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8330: push   r14
    0x21f8332: push   rbx
    0x21f8333: push   rax
    0x21f8334: mov    r14,rdi
    0x21f8337: mov    edi,0x30
    0x21f833c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8341: mov    rbx,rax
    0x21f8344: xorps  xmm0,xmm0
    0x21f8347: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f834b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f834f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8352: mov    rdi,rbx
    0x21f8355: call   1f35ff0 <GameCore::Definition::ExcludedAdjacency::ExcludedAdjacency()@plt>
    0x21f835a: mov    rax,QWORD PTR [r14]
    0x21f835d: xor    esi,esi
    0x21f835f: mov    rdi,r14
    0x21f8362: call   QWORD PTR [rax+0xf8]
    0x21f8368: mov    rdi,rbx
    0x21f836b: mov    esi,eax
    0x21f836d: call   1e435c0 <GameCore::Definition::ExcludedAdjacency::SetDatabaseRowId(int)@plt>
    0x21f8372: mov    rax,QWORD PTR [r14]
    0x21f8375: mov    esi,0x1
    0x21f837a: mov    rdi,r14
    0x21f837d: call   QWORD PTR [rax+0xe8]
    0x21f8383: mov    rdi,rbx
    0x21f8386: mov    rsi,rax
    0x21f8389: call   1e2f6a0 <GameCore::Definition::ExcludedAdjacency::SetTraitType(char const*)@plt>
    0x21f838e: mov    rax,QWORD PTR [r14]
    0x21f8391: mov    esi,0x2
    0x21f8396: mov    rdi,r14
    0x21f8399: call   QWORD PTR [rax+0xe8]
    0x21f839f: mov    rdi,rbx
    0x21f83a2: mov    rsi,rax
    0x21f83a5: call   1e33390 <GameCore::Definition::ExcludedAdjacency::SetYieldChangeId(char const*)@plt>
    0x21f83aa: mov    rax,rbx
    0x21f83ad: add    rsp,0x8
    0x21f83b1: pop    rbx
    0x21f83b2: pop    r14
    0x21f83b4: ret
    0x21f83b5: mov    r14,rax
    0x21f83b8: mov    rdi,rbx
    0x21f83bb: call   1e79f60 <operator delete(void*)@plt>
    0x21f83c0: mov    rdi,r14
    0x21f83c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8330";
}
// XP2 pending 0x21f83d0
const char * GameCore::Definition::ExcludedAdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f83d0: lea    rax,[rip+0xc42576]        # 2e3a94d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4d2d>
    0x21f83d7: ret
    */
    throw "TODO: reconstruct 0x21f83d0";
}
// XP2 pending 0x21f83e0
const char * GameCore::Definition::ExcludedAdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f83e0: lea    rax,[rip+0xc4258f]        # 2e3a976 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4d56>
    0x21f83e7: ret
    */
    throw "TODO: reconstruct 0x21f83e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder
// XP2 pending 0x22927f0
const char * GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22927f0: lea    rax,[rip+0xbb96b5]        # 2e4beac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1628c>
    0x22927f7: ret
    */
    throw "TODO: reconstruct 0x22927f0";
}
// XP2 pending 0x2292830
void GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292830: jmp    1edaf60 <GameCore::Definition::ExcludedAdjacency::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x2292830";
}
#endif // XP2 scaffold
