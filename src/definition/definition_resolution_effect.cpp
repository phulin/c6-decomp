
#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffect
// XP2 pending 0x226b470
GameCore::Definition::ResolutionEffect::ResolutionEffect() {
    /* XP2 assembly
    0x226b470: push   r15
    0x226b472: push   r14
    0x226b474: push   rbx
    0x226b475: mov    rbx,rdi
    0x226b478: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b47d: mov    rax,QWORD PTR [rip+0x18a5cdc]        # 3b11160 <vtable for GameCore::Definition::ResolutionEffect+0xea0f8>
    0x226b484: add    rax,0x10
    0x226b488: mov    QWORD PTR [rbx],rax
    0x226b48b: lea    r14,[rbx+0x20]
    0x226b48f: mov    rdi,r14
    0x226b492: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b497: lea    rdi,[rbx+0x28]
    0x226b49b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b4a0: pop    rbx
    0x226b4a1: pop    r14
    0x226b4a3: pop    r15
    0x226b4a5: ret
    0x226b4a6: mov    r15,rax
    0x226b4a9: mov    rdi,r14
    0x226b4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b4b1: jmp    226b4b6
    0x226b4b3: mov    r15,rax
    0x226b4b6: mov    rdi,rbx
    0x226b4b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b4be: mov    rdi,r15
    0x226b4c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b470";
}
// XP2 pending 0x227fad0
GameCore::Definition::ResolutionEffect::~ResolutionEffect() {
    /* XP2 assembly
    0x227fad0: push   rbx
    0x227fad1: mov    rbx,rdi
    0x227fad4: mov    rax,QWORD PTR [rip+0x1891685]        # 3b11160 <vtable for GameCore::Definition::ResolutionEffect+0xea0f8>
    0x227fadb: add    rax,0x10
    0x227fadf: mov    QWORD PTR [rbx],rax
    0x227fae2: lea    rdi,[rbx+0x28]
    0x227fae6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227faeb: lea    rdi,[rbx+0x20]
    0x227faef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227faf4: mov    rdi,rbx
    0x227faf7: pop    rbx
    0x227faf8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fad0";
}
// XP2 pending 0x227fb00
GameCore::Definition::ResolutionEffect::~ResolutionEffect() {
    /* XP2 assembly
    0x227fb00: push   rbx
    0x227fb01: mov    rbx,rdi
    0x227fb04: call   1f8d550 <GameCore::Definition::ResolutionEffect::~ResolutionEffect()@plt>
    0x227fb09: mov    rdi,rbx
    0x227fb0c: pop    rbx
    0x227fb0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fb00";
}
// XP2 pending 0x231f590
int32 GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const {
    /* XP2 assembly
    0x231f590: mov    eax,DWORD PTR [rdi+0x10]
    0x231f593: ret
    */
    throw "TODO: reconstruct 0x231f590";
}
// XP2 pending 0x226b4d0
void GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226b4d0: mov    DWORD PTR [rdi+0x10],esi
    0x226b4d3: ret
    */
    throw "TODO: reconstruct 0x226b4d0";
}
// XP2 pending 0x22fc990
void GameCore::Definition::ResolutionEffect::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fc990: mov    DWORD PTR [rdi+0x14],esi
    0x22fc993: ret
    */
    throw "TODO: reconstruct 0x22fc990";
}
// XP2 pending 0x2215020
void GameCore::Definition::ResolutionEffect::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x2215020: add    rdi,0x20
    0x2215024: test   rsi,rsi
    0x2215027: je     221502e
    0x2215029: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221502e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2215020";
}
// XP2 pending 0x226b4e0
void GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int32 resolutionEffectId) {
    /* XP2 assembly
    0x226b4e0: mov    DWORD PTR [rdi+0x18],esi
    0x226b4e3: ret
    */
    throw "TODO: reconstruct 0x226b4e0";
}
// XP2 pending 0x2215040
void GameCore::Definition::ResolutionEffect::SetResolutionType(const char * resolutionType) {
    /* XP2 assembly
    0x2215040: add    rdi,0x28
    0x2215044: test   rsi,rsi
    0x2215047: je     221504e
    0x2215049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221504e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2215040";
}
// XP2 pending 0x226b4f0
void GameCore::Definition::ResolutionEffect::SetWhichEffect(int32 whichEffect) {
    /* XP2 assembly
    0x226b4f0: mov    DWORD PTR [rdi+0x1c],esi
    0x226b4f3: ret
    */
    throw "TODO: reconstruct 0x226b4f0";
}
// XP2 pending 0x231dd50
void GameCore::Definition::ResolutionEffect::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dd50: ret
    */
    throw "TODO: reconstruct 0x231dd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffectCollectionBuilder
// XP2 pending 0x2215060
GameCore::Definition::ResolutionEffect * GameCore::Definition::ResolutionEffectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215060: push   r14
    0x2215062: push   rbx
    0x2215063: push   rax
    0x2215064: mov    rbx,rdi
    0x2215067: mov    edi,0x30
    0x221506c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215071: mov    r14,rax
    0x2215074: xorps  xmm0,xmm0
    0x2215077: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221507c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2215081: movaps XMMWORD PTR [r14],xmm0
    0x2215085: mov    rdi,r14
    0x2215088: call   1f844a0 <GameCore::Definition::ResolutionEffect::ResolutionEffect()@plt>
    0x221508d: mov    rax,QWORD PTR [rbx]
    0x2215090: xor    esi,esi
    0x2215092: mov    rdi,rbx
    0x2215095: call   QWORD PTR [rax+0xf8]
    0x221509b: mov    rdi,r14
    0x221509e: mov    esi,eax
    0x22150a0: call   1f48f40 <GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int)@plt>
    0x22150a5: mov    rax,QWORD PTR [rbx]
    0x22150a8: mov    esi,0x1
    0x22150ad: mov    rdi,rbx
    0x22150b0: call   QWORD PTR [rax+0xe8]
    0x22150b6: mov    rdi,r14
    0x22150b9: mov    rsi,rax
    0x22150bc: call   1fad270 <GameCore::Definition::ResolutionEffect::SetModifierId(char const*)@plt>
    0x22150c1: mov    rax,QWORD PTR [rbx]
    0x22150c4: mov    esi,0x2
    0x22150c9: mov    rdi,rbx
    0x22150cc: call   QWORD PTR [rax+0xf8]
    0x22150d2: mov    rdi,r14
    0x22150d5: mov    esi,eax
    0x22150d7: call   1f2ba70 <GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int)@plt>
    0x22150dc: mov    rax,QWORD PTR [rbx]
    0x22150df: mov    esi,0x3
    0x22150e4: mov    rdi,rbx
    0x22150e7: call   QWORD PTR [rax+0xe8]
    0x22150ed: mov    rdi,r14
    0x22150f0: mov    rsi,rax
    0x22150f3: call   1e26700 <GameCore::Definition::ResolutionEffect::SetResolutionType(char const*)@plt>
    0x22150f8: mov    rax,QWORD PTR [rbx]
    0x22150fb: mov    esi,0x4
    0x2215100: mov    rdi,rbx
    0x2215103: call   QWORD PTR [rax+0xf8]
    0x2215109: mov    rdi,r14
    0x221510c: mov    esi,eax
    0x221510e: call   1e35980 <GameCore::Definition::ResolutionEffect::SetWhichEffect(int)@plt>
    0x2215113: mov    rax,r14
    0x2215116: add    rsp,0x8
    0x221511a: pop    rbx
    0x221511b: pop    r14
    0x221511d: ret
    0x221511e: mov    rbx,rax
    0x2215121: mov    rdi,r14
    0x2215124: call   1e79f60 <operator delete(void*)@plt>
    0x2215129: mov    rdi,rbx
    0x221512c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215060";
}
// XP2 pending 0x2215140
const char * GameCore::Definition::ResolutionEffectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215140: lea    rax,[rip+0xc2b611]        # 2e40758 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xab38>
    0x2215147: ret
    */
    throw "TODO: reconstruct 0x2215140";
}
// XP2 pending 0x2215150
const char * GameCore::Definition::ResolutionEffectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215150: lea    rax,[rip+0xc2b628]        # 2e4077f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xab5f>
    0x2215157: ret
    */
    throw "TODO: reconstruct 0x2215150";
}
#endif // XP2 scaffold
