
#if 0 // XP2 scaffold
// GameCore::Definition::Feature_XP2
// XP2 pending 0x2234e30
GameCore::Definition::Feature_XP2::Feature_XP2() {
    /* XP2 assembly
    0x2234e30: push   r14
    0x2234e32: push   rbx
    0x2234e33: push   rax
    0x2234e34: mov    rbx,rdi
    0x2234e37: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234e3c: mov    rax,QWORD PTR [rip+0x18d8ecd]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x2234e43: add    rax,0x10
    0x2234e47: mov    QWORD PTR [rbx],rax
    0x2234e4a: lea    rdi,[rbx+0x20]
    0x2234e4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234e53: add    rsp,0x8
    0x2234e57: pop    rbx
    0x2234e58: pop    r14
    0x2234e5a: ret
    0x2234e5b: mov    r14,rax
    0x2234e5e: mov    rdi,rbx
    0x2234e61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234e66: mov    rdi,r14
    0x2234e69: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234e30";
}
// XP2 pending 0x227bff0
GameCore::Definition::Feature_XP2::~Feature_XP2() {
    /* XP2 assembly
    0x227bff0: push   rbx
    0x227bff1: mov    rbx,rdi
    0x227bff4: mov    rax,QWORD PTR [rip+0x1891d15]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x227bffb: add    rax,0x10
    0x227bfff: mov    QWORD PTR [rbx],rax
    0x227c002: lea    rdi,[rbx+0x20]
    0x227c006: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c00b: mov    rdi,rbx
    0x227c00e: pop    rbx
    0x227c00f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bff0";
}
// XP2 pending 0x227c020
GameCore::Definition::Feature_XP2::~Feature_XP2() {
    /* XP2 assembly
    0x227c020: push   rbx
    0x227c021: mov    rbx,rdi
    0x227c024: call   1f728d0 <GameCore::Definition::Feature_XP2::~Feature_XP2()@plt>
    0x227c029: mov    rdi,rbx
    0x227c02c: pop    rbx
    0x227c02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c020";
}
// XP2 pending 0x2234e70
void GameCore::Definition::Feature_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2234e70: mov    DWORD PTR [rdi+0x10],esi
    0x2234e73: ret
    */
    throw "TODO: reconstruct 0x2234e70";
}
// XP2 pending 0x22cca70
void GameCore::Definition::Feature_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cca70: mov    DWORD PTR [rdi+0x14],esi
    0x22cca73: ret
    */
    throw "TODO: reconstruct 0x22cca70";
}
// XP2 pending 0x231c060
const char * GameCore::Definition::Feature_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c060: add    rdi,0x20
    0x231c064: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c060";
}
// XP2 pending 0x2234e80
void GameCore::Definition::Feature_XP2::SetIsEruptable(bool eruptable) {
    /* XP2 assembly
    0x2234e80: mov    al,BYTE PTR [rdi+0x28]
    0x2234e83: and    al,0xfe
    0x2234e85: or     al,sil
    0x2234e88: mov    BYTE PTR [rdi+0x28],al
    0x2234e8b: ret
    */
    throw "TODO: reconstruct 0x2234e80";
}
// XP2 pending 0x21f9690
void GameCore::Definition::Feature_XP2::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9690: push   r14
    0x21f9692: push   rbx
    0x21f9693: push   rax
    0x21f9694: mov    rbx,rsi
    0x21f9697: mov    r14,rdi
    0x21f969a: lea    rdi,[r14+0x20]
    0x21f969e: test   rbx,rbx
    0x21f96a1: je     21f96b5
    0x21f96a3: mov    rsi,rbx
    0x21f96a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f96ab: mov    rdi,rbx
    0x21f96ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f96b3: jmp    21f96bc
    0x21f96b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f96ba: xor    eax,eax
    0x21f96bc: mov    DWORD PTR [r14+0x18],eax
    0x21f96c0: add    rsp,0x8
    0x21f96c4: pop    rbx
    0x21f96c5: pop    r14
    0x21f96c7: ret
    */
    throw "TODO: reconstruct 0x21f9690";
}
// XP2 pending 0x2234e90
void GameCore::Definition::Feature_XP2::SetIsValidDistrictPlacement(bool validDistrictPlacement) {
    /* XP2 assembly
    0x2234e90: mov    al,BYTE PTR [rdi+0x28]
    0x2234e93: add    sil,sil
    0x2234e96: and    al,0xfd
    0x2234e98: or     al,sil
    0x2234e9b: mov    BYTE PTR [rdi+0x28],al
    0x2234e9e: ret
    */
    throw "TODO: reconstruct 0x2234e90";
}
// XP2 pending 0x2234ea0
void GameCore::Definition::Feature_XP2::SetIsValidForReplacement(bool validForReplacement) {
    /* XP2 assembly
    0x2234ea0: mov    al,BYTE PTR [rdi+0x28]
    0x2234ea3: shl    sil,0x2
    0x2234ea7: and    al,0xfb
    0x2234ea9: or     al,sil
    0x2234eac: mov    BYTE PTR [rdi+0x28],al
    0x2234eaf: ret
    */
    throw "TODO: reconstruct 0x2234ea0";
}
// XP2 pending 0x2234eb0
void GameCore::Definition::Feature_XP2::SetIsValidWonderPlacement(bool validWonderPlacement) {
    /* XP2 assembly
    0x2234eb0: mov    al,BYTE PTR [rdi+0x28]
    0x2234eb3: shl    sil,0x3
    0x2234eb7: and    al,0xf7
    0x2234eb9: or     al,sil
    0x2234ebc: mov    BYTE PTR [rdi+0x28],al
    0x2234ebf: ret
    */
    throw "TODO: reconstruct 0x2234eb0";
}
// XP2 pending 0x2234ec0
void GameCore::Definition::Feature_XP2::SetIsVolcano(bool volcano) {
    /* XP2 assembly
    0x2234ec0: mov    al,BYTE PTR [rdi+0x28]
    0x2234ec3: shl    sil,0x4
    0x2234ec7: and    al,0xef
    0x2234ec9: or     al,sil
    0x2234ecc: mov    BYTE PTR [rdi+0x28],al
    0x2234ecf: ret
    */
    throw "TODO: reconstruct 0x2234ec0";
}
// XP2 pending 0x231c030
void GameCore::Definition::Feature_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c030: push   r14
    0x231c032: push   rbx
    0x231c033: push   rax
    0x231c034: mov    r14,rsi
    0x231c037: mov    rbx,rdi
    0x231c03a: call   1e00d10 <GameCore::Definition::Feature_XP2::GetTypeName() const@plt>
    0x231c03f: mov    rdi,rbx
    0x231c042: mov    rsi,r14
    0x231c045: mov    rdx,rax
    0x231c048: add    rsp,0x8
    0x231c04c: pop    rbx
    0x231c04d: pop    r14
    0x231c04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_XP2CollectionBuilder
// XP2 pending 0x21f96d0
GameCore::Definition::Feature_XP2 * GameCore::Definition::Feature_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f96d0: push   r14
    0x21f96d2: push   rbx
    0x21f96d3: push   rax
    0x21f96d4: mov    rbx,rdi
    0x21f96d7: mov    edi,0x30
    0x21f96dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f96e1: mov    r14,rax
    0x21f96e4: xorps  xmm0,xmm0
    0x21f96e7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f96ec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f96f1: movaps XMMWORD PTR [r14],xmm0
    0x21f96f5: mov    rdi,r14
    0x21f96f8: call   1f50460 <GameCore::Definition::Feature_XP2::Feature_XP2()@plt>
    0x21f96fd: mov    rax,QWORD PTR [rbx]
    0x21f9700: xor    esi,esi
    0x21f9702: mov    rdi,rbx
    0x21f9705: call   QWORD PTR [rax+0xf8]
    0x21f970b: mov    rdi,r14
    0x21f970e: mov    esi,eax
    0x21f9710: call   1e2d320 <GameCore::Definition::Feature_XP2::SetDatabaseRowId(int)@plt>
    0x21f9715: mov    rax,QWORD PTR [rbx]
    0x21f9718: mov    esi,0x1
    0x21f971d: mov    rdi,rbx
    0x21f9720: call   QWORD PTR [rax+0xf0]
    0x21f9726: movzx  esi,al
    0x21f9729: mov    rdi,r14
    0x21f972c: call   1f5afb0 <GameCore::Definition::Feature_XP2::SetIsEruptable(bool)@plt>
    0x21f9731: mov    rax,QWORD PTR [rbx]
    0x21f9734: mov    esi,0x2
    0x21f9739: mov    rdi,rbx
    0x21f973c: call   QWORD PTR [rax+0xe8]
    0x21f9742: mov    rdi,r14
    0x21f9745: mov    rsi,rax
    0x21f9748: call   1e7f2c0 <GameCore::Definition::Feature_XP2::SetFeatureType(char const*)@plt>
    0x21f974d: mov    rax,QWORD PTR [rbx]
    0x21f9750: mov    esi,0x3
    0x21f9755: mov    rdi,rbx
    0x21f9758: call   QWORD PTR [rax+0xf0]
    0x21f975e: movzx  esi,al
    0x21f9761: mov    rdi,r14
    0x21f9764: call   1f72890 <GameCore::Definition::Feature_XP2::SetIsValidDistrictPlacement(bool)@plt>
    0x21f9769: mov    rax,QWORD PTR [rbx]
    0x21f976c: mov    esi,0x4
    0x21f9771: mov    rdi,rbx
    0x21f9774: call   QWORD PTR [rax+0xf0]
    0x21f977a: movzx  esi,al
    0x21f977d: mov    rdi,r14
    0x21f9780: call   1e6f6e0 <GameCore::Definition::Feature_XP2::SetIsValidForReplacement(bool)@plt>
    0x21f9785: mov    rax,QWORD PTR [rbx]
    0x21f9788: mov    esi,0x5
    0x21f978d: mov    rdi,rbx
    0x21f9790: call   QWORD PTR [rax+0xf0]
    0x21f9796: movzx  esi,al
    0x21f9799: mov    rdi,r14
    0x21f979c: call   1f61770 <GameCore::Definition::Feature_XP2::SetIsValidWonderPlacement(bool)@plt>
    0x21f97a1: mov    rax,QWORD PTR [rbx]
    0x21f97a4: mov    esi,0x6
    0x21f97a9: mov    rdi,rbx
    0x21f97ac: call   QWORD PTR [rax+0xf0]
    0x21f97b2: movzx  esi,al
    0x21f97b5: mov    rdi,r14
    0x21f97b8: call   1eaa370 <GameCore::Definition::Feature_XP2::SetIsVolcano(bool)@plt>
    0x21f97bd: mov    rax,r14
    0x21f97c0: add    rsp,0x8
    0x21f97c4: pop    rbx
    0x21f97c5: pop    r14
    0x21f97c7: ret
    0x21f97c8: mov    rbx,rax
    0x21f97cb: mov    rdi,r14
    0x21f97ce: call   1e79f60 <operator delete(void*)@plt>
    0x21f97d3: mov    rdi,rbx
    0x21f97d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f96d0";
}
// XP2 pending 0x21f97e0
const char * GameCore::Definition::Feature_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f97e0: lea    rax,[rip+0xc417ee]        # 2e3afd5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x53b5>
    0x21f97e7: ret
    */
    throw "TODO: reconstruct 0x21f97e0";
}
// XP2 pending 0x21f97f0
const char * GameCore::Definition::Feature_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f97f0: lea    rax,[rip+0xc41800]        # 2e3aff7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x53d7>
    0x21f97f7: ret
    */
    throw "TODO: reconstruct 0x21f97f0";
}
#endif // XP2 scaffold
