
#if 0 // XP2 scaffold
// GameCore::Definition::Visibility_XP2
// XP2 pending 0x22777d0
GameCore::Definition::Visibility_XP2::Visibility_XP2() {
    /* XP2 assembly
    0x22777d0: push   r14
    0x22777d2: push   rbx
    0x22777d3: push   rax
    0x22777d4: mov    rbx,rdi
    0x22777d7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22777dc: mov    rax,QWORD PTR [rip+0x1896075]        # 3b0d858 <vtable for GameCore::Definition::Visibility_XP2+0xe54f0>
    0x22777e3: add    rax,0x10
    0x22777e7: mov    QWORD PTR [rbx],rax
    0x22777ea: lea    rdi,[rbx+0x20]
    0x22777ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22777f3: add    rsp,0x8
    0x22777f7: pop    rbx
    0x22777f8: pop    r14
    0x22777fa: ret
    0x22777fb: mov    r14,rax
    0x22777fe: mov    rdi,rbx
    0x2277801: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277806: mov    rdi,r14
    0x2277809: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22777d0";
}
// XP2 pending 0x2281d00
GameCore::Definition::Visibility_XP2::~Visibility_XP2() {
    /* XP2 assembly
    0x2281d00: push   rbx
    0x2281d01: mov    rbx,rdi
    0x2281d04: mov    rax,QWORD PTR [rip+0x188bb4d]        # 3b0d858 <vtable for GameCore::Definition::Visibility_XP2+0xe54f0>
    0x2281d0b: add    rax,0x10
    0x2281d0f: mov    QWORD PTR [rbx],rax
    0x2281d12: lea    rdi,[rbx+0x20]
    0x2281d16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281d1b: mov    rdi,rbx
    0x2281d1e: pop    rbx
    0x2281d1f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281d00";
}
// XP2 pending 0x2281d30
GameCore::Definition::Visibility_XP2::~Visibility_XP2() {
    /* XP2 assembly
    0x2281d30: push   rbx
    0x2281d31: mov    rbx,rdi
    0x2281d34: call   1eb2190 <GameCore::Definition::Visibility_XP2::~Visibility_XP2()@plt>
    0x2281d39: mov    rdi,rbx
    0x2281d3c: pop    rbx
    0x2281d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281d30";
}
// XP2 pending 0x2277810
void GameCore::Definition::Visibility_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277810: mov    DWORD PTR [rdi+0x10],esi
    0x2277813: ret
    */
    throw "TODO: reconstruct 0x2277810";
}
// XP2 pending 0x23180e0
void GameCore::Definition::Visibility_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23180e0: mov    DWORD PTR [rdi+0x14],esi
    0x23180e3: ret
    */
    throw "TODO: reconstruct 0x23180e0";
}
// XP2 pending 0x2318610
uint32 GameCore::Definition::Visibility_XP2::GetTypeHash() const {
    /* XP2 assembly
    0x2318610: mov    eax,DWORD PTR [rdi+0x18]
    0x2318613: ret
    */
    throw "TODO: reconstruct 0x2318610";
}
// XP2 pending 0x231f350
const char * GameCore::Definition::Visibility_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231f350: add    rdi,0x20
    0x231f354: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f350";
}
// XP2 pending 0x2277820
void GameCore::Definition::Visibility_XP2::SetIsEspionageViewAll(bool espionageViewAll) {
    /* XP2 assembly
    0x2277820: mov    al,BYTE PTR [rdi+0x28]
    0x2277823: and    al,0xfe
    0x2277825: or     al,sil
    0x2277828: mov    BYTE PTR [rdi+0x28],al
    0x227782b: ret
    */
    throw "TODO: reconstruct 0x2277820";
}
// XP2 pending 0x2277830
void GameCore::Definition::Visibility_XP2::SetIsEspionageViewCapital(bool espionageViewCapital) {
    /* XP2 assembly
    0x2277830: mov    al,BYTE PTR [rdi+0x28]
    0x2277833: add    sil,sil
    0x2277836: and    al,0xfd
    0x2277838: or     al,sil
    0x227783b: mov    BYTE PTR [rdi+0x28],al
    0x227783e: ret
    */
    throw "TODO: reconstruct 0x2277830";
}
// XP2 pending 0x221f0f0
void GameCore::Definition::Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x221f0f0: push   r14
    0x221f0f2: push   rbx
    0x221f0f3: push   rax
    0x221f0f4: mov    rbx,rsi
    0x221f0f7: mov    r14,rdi
    0x221f0fa: lea    rdi,[r14+0x20]
    0x221f0fe: test   rbx,rbx
    0x221f101: je     221f115
    0x221f103: mov    rsi,rbx
    0x221f106: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f10b: mov    rdi,rbx
    0x221f10e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f113: jmp    221f11c
    0x221f115: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f11a: xor    eax,eax
    0x221f11c: mov    DWORD PTR [r14+0x18],eax
    0x221f120: add    rsp,0x8
    0x221f124: pop    rbx
    0x221f125: pop    r14
    0x221f127: ret
    */
    throw "TODO: reconstruct 0x221f0f0";
}
// XP2 pending 0x231f320
void GameCore::Definition::Visibility_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f320: push   r14
    0x231f322: push   rbx
    0x231f323: push   rax
    0x231f324: mov    r14,rsi
    0x231f327: mov    rbx,rdi
    0x231f32a: call   1e6bc90 <GameCore::Definition::Visibility_XP2::GetTypeName() const@plt>
    0x231f32f: mov    rdi,rbx
    0x231f332: mov    rsi,r14
    0x231f335: mov    rdx,rax
    0x231f338: add    rsp,0x8
    0x231f33c: pop    rbx
    0x231f33d: pop    r14
    0x231f33f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Visibility_XP2CollectionBuilder
// XP2 pending 0x221f130
GameCore::Definition::Visibility_XP2 * GameCore::Definition::Visibility_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f130: push   r14
    0x221f132: push   rbx
    0x221f133: push   rax
    0x221f134: mov    r14,rdi
    0x221f137: mov    edi,0x30
    0x221f13c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f141: mov    rbx,rax
    0x221f144: xorps  xmm0,xmm0
    0x221f147: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f14b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f14f: movaps XMMWORD PTR [rbx],xmm0
    0x221f152: mov    rdi,rbx
    0x221f155: call   1efc880 <GameCore::Definition::Visibility_XP2::Visibility_XP2()@plt>
    0x221f15a: mov    rax,QWORD PTR [r14]
    0x221f15d: xor    esi,esi
    0x221f15f: mov    rdi,r14
    0x221f162: call   QWORD PTR [rax+0xf8]
    0x221f168: mov    rdi,rbx
    0x221f16b: mov    esi,eax
    0x221f16d: call   1ecc1a0 <GameCore::Definition::Visibility_XP2::SetDatabaseRowId(int)@plt>
    0x221f172: mov    rax,QWORD PTR [r14]
    0x221f175: mov    esi,0x1
    0x221f17a: mov    rdi,r14
    0x221f17d: call   QWORD PTR [rax+0xf0]
    0x221f183: movzx  esi,al
    0x221f186: mov    rdi,rbx
    0x221f189: call   1e6c4e0 <GameCore::Definition::Visibility_XP2::SetIsEspionageViewAll(bool)@plt>
    0x221f18e: mov    rax,QWORD PTR [r14]
    0x221f191: mov    esi,0x2
    0x221f196: mov    rdi,r14
    0x221f199: call   QWORD PTR [rax+0xf0]
    0x221f19f: movzx  esi,al
    0x221f1a2: mov    rdi,rbx
    0x221f1a5: call   1fb7380 <GameCore::Definition::Visibility_XP2::SetIsEspionageViewCapital(bool)@plt>
    0x221f1aa: mov    rax,QWORD PTR [r14]
    0x221f1ad: mov    esi,0x3
    0x221f1b2: mov    rdi,r14
    0x221f1b5: call   QWORD PTR [rax+0xe8]
    0x221f1bb: mov    rdi,rbx
    0x221f1be: mov    rsi,rax
    0x221f1c1: call   1ecaf90 <GameCore::Definition::Visibility_XP2::SetVisibilityType(char const*)@plt>
    0x221f1c6: mov    rax,rbx
    0x221f1c9: add    rsp,0x8
    0x221f1cd: pop    rbx
    0x221f1ce: pop    r14
    0x221f1d0: ret
    0x221f1d1: mov    r14,rax
    0x221f1d4: mov    rdi,rbx
    0x221f1d7: call   1e79f60 <operator delete(void*)@plt>
    0x221f1dc: mov    rdi,r14
    0x221f1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f130";
}
// XP2 pending 0x221f1f0
const char * GameCore::Definition::Visibility_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f1f0: lea    rax,[rip+0xc24706]        # 2e438fd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdcdd>
    0x221f1f7: ret
    */
    throw "TODO: reconstruct 0x221f1f0";
}
// XP2 pending 0x221f200
const char * GameCore::Definition::Visibility_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f200: lea    rax,[rip+0xc2471c]        # 2e43923 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd03>
    0x221f207: ret
    */
    throw "TODO: reconstruct 0x221f200";
}
#endif // XP2 scaffold
