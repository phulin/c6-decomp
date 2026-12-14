
#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTrait
// XP2 pending 0x222a7f0
GameCore::Definition::CivilizationTrait::CivilizationTrait() {
    /* XP2 assembly
    0x222a7f0: push   r15
    0x222a7f2: push   r14
    0x222a7f4: push   rbx
    0x222a7f5: mov    rbx,rdi
    0x222a7f8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a7fd: mov    rax,QWORD PTR [rip+0x18f4554]        # 3b1ed58 <vtable for GameCore::Definition::CivilizationTrait+0xfabb0>
    0x222a804: add    rax,0x10
    0x222a808: mov    QWORD PTR [rbx],rax
    0x222a80b: lea    r14,[rbx+0x20]
    0x222a80f: mov    rdi,r14
    0x222a812: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a817: lea    rdi,[rbx+0x28]
    0x222a81b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a820: pop    rbx
    0x222a821: pop    r14
    0x222a823: pop    r15
    0x222a825: ret
    0x222a826: mov    r15,rax
    0x222a829: mov    rdi,r14
    0x222a82c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a831: jmp    222a836
    0x222a833: mov    r15,rax
    0x222a836: mov    rdi,rbx
    0x222a839: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a83e: mov    rdi,r15
    0x222a841: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a7f0";
}
// XP2 pending 0x227a0f0
GameCore::Definition::CivilizationTrait::~CivilizationTrait() {
    /* XP2 assembly
    0x227a0f0: push   rbx
    0x227a0f1: mov    rbx,rdi
    0x227a0f4: mov    rax,QWORD PTR [rip+0x18a4c5d]        # 3b1ed58 <vtable for GameCore::Definition::CivilizationTrait+0xfabb0>
    0x227a0fb: add    rax,0x10
    0x227a0ff: mov    QWORD PTR [rbx],rax
    0x227a102: lea    rdi,[rbx+0x28]
    0x227a106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a10b: lea    rdi,[rbx+0x20]
    0x227a10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a114: mov    rdi,rbx
    0x227a117: pop    rbx
    0x227a118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a0f0";
}
// XP2 pending 0x227a120
GameCore::Definition::CivilizationTrait::~CivilizationTrait() {
    /* XP2 assembly
    0x227a120: push   rbx
    0x227a121: mov    rbx,rdi
    0x227a124: call   1e905b0 <GameCore::Definition::CivilizationTrait::~CivilizationTrait()@plt>
    0x227a129: mov    rdi,rbx
    0x227a12c: pop    rbx
    0x227a12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a120";
}
// XP2 pending 0x222a850
void GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222a850: mov    DWORD PTR [rdi+0x10],esi
    0x222a853: ret
    */
    throw "TODO: reconstruct 0x222a850";
}
// XP2 pending 0x22b8b20
void GameCore::Definition::CivilizationTrait::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b8b20: mov    DWORD PTR [rdi+0x14],esi
    0x22b8b23: ret
    */
    throw "TODO: reconstruct 0x22b8b20";
}
// XP2 pending 0x263d600
const char * GameCore::Definition::CivilizationTrait::GetCivilizationType() const {
    /* XP2 assembly
    0x263d600: add    rdi,0x20
    0x263d604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x263d600";
}
// XP2 pending 0x263d6a0
uint32 GameCore::Definition::CivilizationTrait::GetCivilizationTypeHash() const {
    /* XP2 assembly
    0x263d6a0: mov    eax,DWORD PTR [rdi+0x18]
    0x263d6a3: ret
    */
    throw "TODO: reconstruct 0x263d6a0";
}
// XP2 pending 0x21f0130
void GameCore::Definition::CivilizationTrait::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21f0130: push   r14
    0x21f0132: push   rbx
    0x21f0133: push   rax
    0x21f0134: mov    rbx,rsi
    0x21f0137: mov    r14,rdi
    0x21f013a: lea    rdi,[r14+0x20]
    0x21f013e: test   rbx,rbx
    0x21f0141: je     21f0155
    0x21f0143: mov    rsi,rbx
    0x21f0146: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f014b: mov    rdi,rbx
    0x21f014e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f0153: jmp    21f015c
    0x21f0155: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f015a: xor    eax,eax
    0x21f015c: mov    DWORD PTR [r14+0x18],eax
    0x21f0160: add    rsp,0x8
    0x21f0164: pop    rbx
    0x21f0165: pop    r14
    0x21f0167: ret
    */
    throw "TODO: reconstruct 0x21f0130";
}
// XP2 pending 0x263d5b0
const char * GameCore::Definition::CivilizationTrait::GetTraitType() const {
    /* XP2 assembly
    0x263d5b0: add    rdi,0x28
    0x263d5b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x263d5b0";
}
// XP2 pending 0x263d680
uint32 GameCore::Definition::CivilizationTrait::GetTraitTypeHash() const {
    /* XP2 assembly
    0x263d680: mov    eax,DWORD PTR [rdi+0x1c]
    0x263d683: ret
    */
    throw "TODO: reconstruct 0x263d680";
}
// XP2 pending 0x21f0170
void GameCore::Definition::CivilizationTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f0170: push   r14
    0x21f0172: push   rbx
    0x21f0173: push   rax
    0x21f0174: mov    rbx,rsi
    0x21f0177: mov    r14,rdi
    0x21f017a: lea    rdi,[r14+0x28]
    0x21f017e: test   rbx,rbx
    0x21f0181: je     21f0195
    0x21f0183: mov    rsi,rbx
    0x21f0186: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f018b: mov    rdi,rbx
    0x21f018e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f0193: jmp    21f019c
    0x21f0195: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f019a: xor    eax,eax
    0x21f019c: mov    DWORD PTR [r14+0x1c],eax
    0x21f01a0: add    rsp,0x8
    0x21f01a4: pop    rbx
    0x21f01a5: pop    r14
    0x21f01a7: ret
    */
    throw "TODO: reconstruct 0x21f0170";
}
// XP2 pending 0x231b430
void GameCore::Definition::CivilizationTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b430: ret
    */
    throw "TODO: reconstruct 0x231b430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTraitCollectionBuilder
// XP2 pending 0x21f01b0
GameCore::Definition::CivilizationTrait * GameCore::Definition::CivilizationTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f01b0: push   r14
    0x21f01b2: push   rbx
    0x21f01b3: push   rax
    0x21f01b4: mov    r14,rdi
    0x21f01b7: mov    edi,0x30
    0x21f01bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f01c1: mov    rbx,rax
    0x21f01c4: xorps  xmm0,xmm0
    0x21f01c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f01cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f01cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f01d2: mov    rdi,rbx
    0x21f01d5: call   1e60f60 <GameCore::Definition::CivilizationTrait::CivilizationTrait()@plt>
    0x21f01da: mov    rax,QWORD PTR [r14]
    0x21f01dd: xor    esi,esi
    0x21f01df: mov    rdi,r14
    0x21f01e2: call   QWORD PTR [rax+0xf8]
    0x21f01e8: mov    rdi,rbx
    0x21f01eb: mov    esi,eax
    0x21f01ed: call   1e6e1b0 <GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int)@plt>
    0x21f01f2: mov    rax,QWORD PTR [r14]
    0x21f01f5: mov    esi,0x1
    0x21f01fa: mov    rdi,r14
    0x21f01fd: call   QWORD PTR [rax+0xe8]
    0x21f0203: mov    rdi,rbx
    0x21f0206: mov    rsi,rax
    0x21f0209: call   1e93c60 <GameCore::Definition::CivilizationTrait::SetCivilizationType(char const*)@plt>
    0x21f020e: mov    rax,QWORD PTR [r14]
    0x21f0211: mov    esi,0x2
    0x21f0216: mov    rdi,r14
    0x21f0219: call   QWORD PTR [rax+0xe8]
    0x21f021f: mov    rdi,rbx
    0x21f0222: mov    rsi,rax
    0x21f0225: call   1f5a8b0 <GameCore::Definition::CivilizationTrait::SetTraitType(char const*)@plt>
    0x21f022a: mov    rax,rbx
    0x21f022d: add    rsp,0x8
    0x21f0231: pop    rbx
    0x21f0232: pop    r14
    0x21f0234: ret
    0x21f0235: mov    r14,rax
    0x21f0238: mov    rdi,rbx
    0x21f023b: call   1e79f60 <operator delete(void*)@plt>
    0x21f0240: mov    rdi,r14
    0x21f0243: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f01b0";
}
// XP2 pending 0x21f0250
const char * GameCore::Definition::CivilizationTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0250: lea    rax,[rip+0xc4817c]        # 2e383d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x27b3>
    0x21f0257: ret
    */
    throw "TODO: reconstruct 0x21f0250";
}
// XP2 pending 0x21f0260
const char * GameCore::Definition::CivilizationTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0260: lea    rax,[rip+0xc48194]        # 2e383fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x27db>
    0x21f0267: ret
    */
    throw "TODO: reconstruct 0x21f0260";
}
#endif // XP2 scaffold
