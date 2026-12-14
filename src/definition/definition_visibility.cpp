
#if 0 // XP2 scaffold
// GameCore::Definition::Visibility
// XP2 pending 0x2277750
GameCore::Definition::Visibility::Visibility() {
    /* XP2 assembly
    0x2277750: push   r15
    0x2277752: push   r14
    0x2277754: push   rbx
    0x2277755: mov    rbx,rdi
    0x2277758: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227775d: mov    rax,QWORD PTR [rip+0x1897304]        # 3b0ea68 <vtable for GameCore::Definition::Visibility+0xe6740>
    0x2277764: add    rax,0x10
    0x2277768: mov    QWORD PTR [rbx],rax
    0x227776b: lea    r14,[rbx+0x20]
    0x227776f: mov    rdi,r14
    0x2277772: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277777: lea    rdi,[rbx+0x28]
    0x227777b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277780: pop    rbx
    0x2277781: pop    r14
    0x2277783: pop    r15
    0x2277785: ret
    0x2277786: mov    r15,rax
    0x2277789: mov    rdi,r14
    0x227778c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277791: jmp    2277796
    0x2277793: mov    r15,rax
    0x2277796: mov    rdi,rbx
    0x2277799: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227779e: mov    rdi,r15
    0x22777a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277750";
}
// XP2 pending 0x2281cb0
GameCore::Definition::Visibility::~Visibility() {
    /* XP2 assembly
    0x2281cb0: push   rbx
    0x2281cb1: mov    rbx,rdi
    0x2281cb4: mov    rax,QWORD PTR [rip+0x188cdad]        # 3b0ea68 <vtable for GameCore::Definition::Visibility+0xe6740>
    0x2281cbb: add    rax,0x10
    0x2281cbf: mov    QWORD PTR [rbx],rax
    0x2281cc2: lea    rdi,[rbx+0x28]
    0x2281cc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ccb: lea    rdi,[rbx+0x20]
    0x2281ccf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281cd4: mov    rdi,rbx
    0x2281cd7: pop    rbx
    0x2281cd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281cb0";
}
// XP2 pending 0x2281ce0
GameCore::Definition::Visibility::~Visibility() {
    /* XP2 assembly
    0x2281ce0: push   rbx
    0x2281ce1: mov    rbx,rdi
    0x2281ce4: call   1e7ce60 <GameCore::Definition::Visibility::~Visibility()@plt>
    0x2281ce9: mov    rdi,rbx
    0x2281cec: pop    rbx
    0x2281ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281ce0";
}
// XP2 pending 0x229c650
int32 GameCore::Definition::Visibility::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c650: mov    eax,DWORD PTR [rdi+0x10]
    0x229c653: ret
    */
    throw "TODO: reconstruct 0x229c650";
}
// XP2 pending 0x22777b0
void GameCore::Definition::Visibility::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22777b0: mov    DWORD PTR [rdi+0x10],esi
    0x22777b3: ret
    */
    throw "TODO: reconstruct 0x22777b0";
}
// XP2 pending 0x23178b0
void GameCore::Definition::Visibility::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23178b0: mov    DWORD PTR [rdi+0x14],esi
    0x23178b3: ret
    */
    throw "TODO: reconstruct 0x23178b0";
}
// XP2 pending 0x2317de0
uint32 GameCore::Definition::Visibility::GetTypeHash() const {
    /* XP2 assembly
    0x2317de0: mov    eax,DWORD PTR [rdi+0x18]
    0x2317de3: ret
    */
    throw "TODO: reconstruct 0x2317de0";
}
// XP2 pending 0x231f2f0
const char * GameCore::Definition::Visibility::GetTypeName() const {
    /* XP2 assembly
    0x231f2f0: add    rdi,0x28
    0x231f2f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f2f0";
}
// XP2 pending 0x221efb0
void GameCore::Definition::Visibility::SetName(const char * name) {
    /* XP2 assembly
    0x221efb0: add    rdi,0x20
    0x221efb4: test   rsi,rsi
    0x221efb7: je     221efbe
    0x221efb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221efbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221efb0";
}
// XP2 pending 0x22777c0
void GameCore::Definition::Visibility::SetIsRevealAgendas(bool revealAgendas) {
    /* XP2 assembly
    0x22777c0: mov    al,BYTE PTR [rdi+0x30]
    0x22777c3: and    al,0xfe
    0x22777c5: or     al,sil
    0x22777c8: mov    BYTE PTR [rdi+0x30],al
    0x22777cb: ret
    */
    throw "TODO: reconstruct 0x22777c0";
}
// XP2 pending 0x221efd0
void GameCore::Definition::Visibility::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x221efd0: push   r14
    0x221efd2: push   rbx
    0x221efd3: push   rax
    0x221efd4: mov    rbx,rsi
    0x221efd7: mov    r14,rdi
    0x221efda: lea    rdi,[r14+0x28]
    0x221efde: test   rbx,rbx
    0x221efe1: je     221eff5
    0x221efe3: mov    rsi,rbx
    0x221efe6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221efeb: mov    rdi,rbx
    0x221efee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221eff3: jmp    221effc
    0x221eff5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221effa: xor    eax,eax
    0x221effc: mov    DWORD PTR [r14+0x18],eax
    0x221f000: add    rsp,0x8
    0x221f004: pop    rbx
    0x221f005: pop    r14
    0x221f007: ret
    */
    throw "TODO: reconstruct 0x221efd0";
}
// XP2 pending 0x231f2c0
void GameCore::Definition::Visibility::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f2c0: push   r14
    0x231f2c2: push   rbx
    0x231f2c3: push   rax
    0x231f2c4: mov    r14,rsi
    0x231f2c7: mov    rbx,rdi
    0x231f2ca: call   1ead220 <GameCore::Definition::Visibility::GetTypeName() const@plt>
    0x231f2cf: mov    rdi,rbx
    0x231f2d2: mov    rsi,r14
    0x231f2d5: mov    rdx,rax
    0x231f2d8: add    rsp,0x8
    0x231f2dc: pop    rbx
    0x231f2dd: pop    r14
    0x231f2df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::VisibilityCollectionBuilder
// XP2 pending 0x221f010
GameCore::Definition::Visibility * GameCore::Definition::VisibilityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f010: push   r14
    0x221f012: push   rbx
    0x221f013: push   rax
    0x221f014: mov    r14,rdi
    0x221f017: mov    edi,0x38
    0x221f01c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f021: mov    rbx,rax
    0x221f024: xorps  xmm0,xmm0
    0x221f027: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f02b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f02f: movaps XMMWORD PTR [rbx],xmm0
    0x221f032: mov    QWORD PTR [rbx+0x30],0x0
    0x221f03a: mov    rdi,rbx
    0x221f03d: call   1f8da60 <GameCore::Definition::Visibility::Visibility()@plt>
    0x221f042: mov    rax,QWORD PTR [r14]
    0x221f045: xor    esi,esi
    0x221f047: mov    rdi,r14
    0x221f04a: call   QWORD PTR [rax+0xf8]
    0x221f050: mov    rdi,rbx
    0x221f053: mov    esi,eax
    0x221f055: call   1f024e0 <GameCore::Definition::Visibility::SetDatabaseRowId(int)@plt>
    0x221f05a: mov    rax,QWORD PTR [r14]
    0x221f05d: mov    esi,0x1
    0x221f062: mov    rdi,r14
    0x221f065: call   QWORD PTR [rax+0xe8]
    0x221f06b: mov    rdi,rbx
    0x221f06e: mov    rsi,rax
    0x221f071: call   1e85c70 <GameCore::Definition::Visibility::SetName(char const*)@plt>
    0x221f076: mov    rax,QWORD PTR [r14]
    0x221f079: mov    esi,0x2
    0x221f07e: mov    rdi,r14
    0x221f081: call   QWORD PTR [rax+0xf0]
    0x221f087: movzx  esi,al
    0x221f08a: mov    rdi,rbx
    0x221f08d: call   1ebb490 <GameCore::Definition::Visibility::SetIsRevealAgendas(bool)@plt>
    0x221f092: mov    rax,QWORD PTR [r14]
    0x221f095: mov    esi,0x3
    0x221f09a: mov    rdi,r14
    0x221f09d: call   QWORD PTR [rax+0xe8]
    0x221f0a3: mov    rdi,rbx
    0x221f0a6: mov    rsi,rax
    0x221f0a9: call   1e01250 <GameCore::Definition::Visibility::SetVisibilityType(char const*)@plt>
    0x221f0ae: mov    rax,rbx
    0x221f0b1: add    rsp,0x8
    0x221f0b5: pop    rbx
    0x221f0b6: pop    r14
    0x221f0b8: ret
    0x221f0b9: mov    r14,rax
    0x221f0bc: mov    rdi,rbx
    0x221f0bf: call   1e79f60 <operator delete(void*)@plt>
    0x221f0c4: mov    rdi,r14
    0x221f0c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f010";
}
// XP2 pending 0x221f0d0
const char * GameCore::Definition::VisibilityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f0d0: lea    rax,[rip+0xc247b1]        # 2e43888 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdc68>
    0x221f0d7: ret
    */
    throw "TODO: reconstruct 0x221f0d0";
}
// XP2 pending 0x221f0e0
const char * GameCore::Definition::VisibilityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f0e0: lea    rax,[rip+0xc247c3]        # 2e438aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdc8a>
    0x221f0e7: ret
    */
    throw "TODO: reconstruct 0x221f0e0";
}
#endif // XP2 scaffold
