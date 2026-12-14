
#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplace
// XP2 pending 0x222ffb0
GameCore::Definition::DistrictReplace::DistrictReplace() {
    /* XP2 assembly
    0x222ffb0: push   r15
    0x222ffb2: push   r14
    0x222ffb4: push   rbx
    0x222ffb5: mov    rbx,rdi
    0x222ffb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222ffbd: mov    rax,QWORD PTR [rip+0x18e7dd4]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x222ffc4: add    rax,0x10
    0x222ffc8: mov    QWORD PTR [rbx],rax
    0x222ffcb: lea    r14,[rbx+0x20]
    0x222ffcf: mov    rdi,r14
    0x222ffd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffd7: lea    rdi,[rbx+0x28]
    0x222ffdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffe0: pop    rbx
    0x222ffe1: pop    r14
    0x222ffe3: pop    r15
    0x222ffe5: ret
    0x222ffe6: mov    r15,rax
    0x222ffe9: mov    rdi,r14
    0x222ffec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222fff1: jmp    222fff6
    0x222fff3: mov    r15,rax
    0x222fff6: mov    rdi,rbx
    0x222fff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222fffe: mov    rdi,r15
    0x2230001: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ffb0";
}
// XP2 pending 0x227b0a0
GameCore::Definition::DistrictReplace::~DistrictReplace() {
    /* XP2 assembly
    0x227b0a0: push   rbx
    0x227b0a1: mov    rbx,rdi
    0x227b0a4: mov    rax,QWORD PTR [rip+0x189cced]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x227b0ab: add    rax,0x10
    0x227b0af: mov    QWORD PTR [rbx],rax
    0x227b0b2: lea    rdi,[rbx+0x28]
    0x227b0b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0bb: lea    rdi,[rbx+0x20]
    0x227b0bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0c4: mov    rdi,rbx
    0x227b0c7: pop    rbx
    0x227b0c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b0a0";
}
// XP2 pending 0x227b0d0
GameCore::Definition::DistrictReplace::~DistrictReplace() {
    /* XP2 assembly
    0x227b0d0: push   rbx
    0x227b0d1: mov    rbx,rdi
    0x227b0d4: call   1e51b30 <GameCore::Definition::DistrictReplace::~DistrictReplace()@plt>
    0x227b0d9: mov    rdi,rbx
    0x227b0dc: pop    rbx
    0x227b0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b0d0";
}
// XP2 pending 0x228f240
int32 GameCore::Definition::DistrictReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228f240: mov    eax,DWORD PTR [rdi+0x10]
    0x228f243: ret
    */
    throw "TODO: reconstruct 0x228f240";
}
// XP2 pending 0x2230010
void GameCore::Definition::DistrictReplace::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230010: mov    DWORD PTR [rdi+0x10],esi
    0x2230013: ret
    */
    throw "TODO: reconstruct 0x2230010";
}
// XP2 pending 0x22c4d90
void GameCore::Definition::DistrictReplace::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c4d90: mov    DWORD PTR [rdi+0x14],esi
    0x22c4d93: ret
    */
    throw "TODO: reconstruct 0x22c4d90";
}
// XP2 pending 0x231bb70
const char * GameCore::Definition::DistrictReplace::GetTypeName() const {
    /* XP2 assembly
    0x231bb70: add    rdi,0x20
    0x231bb74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231bb70";
}
// XP2 pending 0x21f5320
void GameCore::Definition::DistrictReplace::SetCivUniqueDistrictType(const char * civUniqueDistrictType) {
    /* XP2 assembly
    0x21f5320: push   r14
    0x21f5322: push   rbx
    0x21f5323: push   rax
    0x21f5324: mov    rbx,rsi
    0x21f5327: mov    r14,rdi
    0x21f532a: lea    rdi,[r14+0x20]
    0x21f532e: test   rbx,rbx
    0x21f5331: je     21f5345
    0x21f5333: mov    rsi,rbx
    0x21f5336: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f533b: mov    rdi,rbx
    0x21f533e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5343: jmp    21f534c
    0x21f5345: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f534a: xor    eax,eax
    0x21f534c: mov    DWORD PTR [r14+0x18],eax
    0x21f5350: add    rsp,0x8
    0x21f5354: pop    rbx
    0x21f5355: pop    r14
    0x21f5357: ret
    */
    throw "TODO: reconstruct 0x21f5320";
}
// XP2 pending 0x21f5360
void GameCore::Definition::DistrictReplace::SetReplacesDistrictType(const char * replacesDistrictType) {
    /* XP2 assembly
    0x21f5360: add    rdi,0x28
    0x21f5364: test   rsi,rsi
    0x21f5367: je     21f536e
    0x21f5369: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f536e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5360";
}
// XP2 pending 0x228f9d0
void GameCore::Definition::DistrictReplace::SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference) {
    /* XP2 assembly
    0x228f9d0: mov    QWORD PTR [rdi+0x30],rsi
    0x228f9d4: ret
    */
    throw "TODO: reconstruct 0x228f9d0";
}
// XP2 pending 0x228fa00
void GameCore::Definition::DistrictReplace::SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference) {
    /* XP2 assembly
    0x228fa00: mov    QWORD PTR [rdi+0x38],rsi
    0x228fa04: ret
    */
    throw "TODO: reconstruct 0x228fa00";
}
// XP2 pending 0x231bb40
void GameCore::Definition::DistrictReplace::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb40: push   r14
    0x231bb42: push   rbx
    0x231bb43: push   rax
    0x231bb44: mov    r14,rsi
    0x231bb47: mov    rbx,rdi
    0x231bb4a: call   1f32cd0 <GameCore::Definition::DistrictReplace::GetTypeName() const@plt>
    0x231bb4f: mov    rdi,rbx
    0x231bb52: mov    rsi,r14
    0x231bb55: mov    rdx,rax
    0x231bb58: add    rsp,0x8
    0x231bb5c: pop    rbx
    0x231bb5d: pop    r14
    0x231bb5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder
// XP2 pending 0x228f990
const char * GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f990: lea    rax,[rip+0xbbb395]        # 2e4ad2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1510c>
    0x228f997: ret
    */
    throw "TODO: reconstruct 0x228f990";
}
// XP2 pending 0x228f9c0
void GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference) {
    /* XP2 assembly
    0x228f9c0: jmp    1f586c0 <GameCore::Definition::DistrictReplace::SetBaseDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228f9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceCollectionBuilder
// XP2 pending 0x21f5380
GameCore::Definition::DistrictReplace * GameCore::Definition::DistrictReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5380: push   r14
    0x21f5382: push   rbx
    0x21f5383: push   rax
    0x21f5384: mov    r14,rdi
    0x21f5387: mov    edi,0x40
    0x21f538c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5391: mov    rbx,rax
    0x21f5394: xorps  xmm0,xmm0
    0x21f5397: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f539b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f539f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f53a3: movaps XMMWORD PTR [rbx],xmm0
    0x21f53a6: mov    rdi,rbx
    0x21f53a9: call   1e73b10 <GameCore::Definition::DistrictReplace::DistrictReplace()@plt>
    0x21f53ae: mov    rax,QWORD PTR [r14]
    0x21f53b1: xor    esi,esi
    0x21f53b3: mov    rdi,r14
    0x21f53b6: call   QWORD PTR [rax+0xf8]
    0x21f53bc: mov    rdi,rbx
    0x21f53bf: mov    esi,eax
    0x21f53c1: call   1f31350 <GameCore::Definition::DistrictReplace::SetDatabaseRowId(int)@plt>
    0x21f53c6: mov    rax,QWORD PTR [r14]
    0x21f53c9: mov    esi,0x1
    0x21f53ce: mov    rdi,r14
    0x21f53d1: call   QWORD PTR [rax+0xe8]
    0x21f53d7: mov    rdi,rbx
    0x21f53da: mov    rsi,rax
    0x21f53dd: call   1fb1860 <GameCore::Definition::DistrictReplace::SetCivUniqueDistrictType(char const*)@plt>
    0x21f53e2: mov    rax,QWORD PTR [r14]
    0x21f53e5: mov    esi,0x2
    0x21f53ea: mov    rdi,r14
    0x21f53ed: call   QWORD PTR [rax+0xe8]
    0x21f53f3: mov    rdi,rbx
    0x21f53f6: mov    rsi,rax
    0x21f53f9: call   1e3e6b0 <GameCore::Definition::DistrictReplace::SetReplacesDistrictType(char const*)@plt>
    0x21f53fe: mov    rax,rbx
    0x21f5401: add    rsp,0x8
    0x21f5405: pop    rbx
    0x21f5406: pop    r14
    0x21f5408: ret
    0x21f5409: mov    r14,rax
    0x21f540c: mov    rdi,rbx
    0x21f540f: call   1e79f60 <operator delete(void*)@plt>
    0x21f5414: mov    rdi,r14
    0x21f5417: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5380";
}
// XP2 pending 0x21f5420
const char * GameCore::Definition::DistrictReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5420: lea    rax,[rip+0xc44720]        # 2e39b47 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3f27>
    0x21f5427: ret
    */
    throw "TODO: reconstruct 0x21f5420";
}
// XP2 pending 0x21f5430
const char * GameCore::Definition::DistrictReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5430: lea    rax,[rip+0xc44736]        # 2e39b6d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3f4d>
    0x21f5437: ret
    */
    throw "TODO: reconstruct 0x21f5430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder
// XP2 pending 0x228f9e0
const char * GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f9e0: lea    rax,[rip+0xbbb3ea]        # 2e4add1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x151b1>
    0x228f9e7: ret
    */
    throw "TODO: reconstruct 0x228f9e0";
}
// XP2 pending 0x228f9f0
void GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference) {
    /* XP2 assembly
    0x228f9f0: jmp    1f08110 <GameCore::Definition::DistrictReplace::SetReplacementDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228f9f0";
}
#endif // XP2 scaffold
