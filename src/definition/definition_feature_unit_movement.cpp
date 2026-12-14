
#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovementCollectionBuilder
// XP2 pending 0x21f95b0
GameCore::Definition::Feature_UnitMovement * GameCore::Definition::Feature_UnitMovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f95b0: push   r14
    0x21f95b2: push   rbx
    0x21f95b3: push   rax
    0x21f95b4: mov    r14,rdi
    0x21f95b7: mov    edi,0x30
    0x21f95bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f95c1: mov    rbx,rax
    0x21f95c4: xorps  xmm0,xmm0
    0x21f95c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f95cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f95cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f95d2: mov    rdi,rbx
    0x21f95d5: call   1e2c3f0 <GameCore::Definition::Feature_UnitMovement::Feature_UnitMovement()@plt>
    0x21f95da: mov    rax,QWORD PTR [r14]
    0x21f95dd: xor    esi,esi
    0x21f95df: mov    rdi,r14
    0x21f95e2: call   QWORD PTR [rax+0xf8]
    0x21f95e8: mov    rdi,rbx
    0x21f95eb: mov    esi,eax
    0x21f95ed: call   1e6e3f0 <GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int)@plt>
    0x21f95f2: mov    rax,QWORD PTR [r14]
    0x21f95f5: mov    esi,0x1
    0x21f95fa: mov    rdi,r14
    0x21f95fd: call   QWORD PTR [rax+0xf0]
    0x21f9603: movzx  esi,al
    0x21f9606: mov    rdi,rbx
    0x21f9609: call   1fada20 <GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool)@plt>
    0x21f960e: mov    rax,QWORD PTR [r14]
    0x21f9611: mov    esi,0x2
    0x21f9616: mov    rdi,r14
    0x21f9619: call   QWORD PTR [rax+0xf0]
    0x21f961f: movzx  esi,al
    0x21f9622: mov    rdi,rbx
    0x21f9625: call   1e79b80 <GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool)@plt>
    0x21f962a: mov    rax,QWORD PTR [r14]
    0x21f962d: mov    esi,0x3
    0x21f9632: mov    rdi,r14
    0x21f9635: call   QWORD PTR [rax+0xe8]
    0x21f963b: mov    rdi,rbx
    0x21f963e: mov    rsi,rax
    0x21f9641: call   1f4ef00 <GameCore::Definition::Feature_UnitMovement::SetFeatureType(char const*)@plt>
    0x21f9646: mov    rax,rbx
    0x21f9649: add    rsp,0x8
    0x21f964d: pop    rbx
    0x21f964e: pop    r14
    0x21f9650: ret
    0x21f9651: mov    r14,rax
    0x21f9654: mov    rdi,rbx
    0x21f9657: call   1e79f60 <operator delete(void*)@plt>
    0x21f965c: mov    rdi,r14
    0x21f965f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f95b0";
}
// XP2 pending 0x21f9670
const char * GameCore::Definition::Feature_UnitMovementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9670: lea    rax,[rip+0xc418cb]        # 2e3af42 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5322>
    0x21f9677: ret
    */
    throw "TODO: reconstruct 0x21f9670";
}
// XP2 pending 0x21f9680
const char * GameCore::Definition::Feature_UnitMovementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9680: lea    rax,[rip+0xc418e6]        # 2e3af6d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x534d>
    0x21f9687: ret
    */
    throw "TODO: reconstruct 0x21f9680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovement
// XP2 pending 0x2234dc0
GameCore::Definition::Feature_UnitMovement::Feature_UnitMovement() {
    /* XP2 assembly
    0x2234dc0: push   r14
    0x2234dc2: push   rbx
    0x2234dc3: push   rax
    0x2234dc4: mov    rbx,rdi
    0x2234dc7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234dcc: mov    rax,QWORD PTR [rip+0x18e2ca5]        # 3b17a78 <vtable for GameCore::Definition::Feature_UnitMovement+0xf2b50>
    0x2234dd3: add    rax,0x10
    0x2234dd7: mov    QWORD PTR [rbx],rax
    0x2234dda: lea    rdi,[rbx+0x20]
    0x2234dde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234de3: add    rsp,0x8
    0x2234de7: pop    rbx
    0x2234de8: pop    r14
    0x2234dea: ret
    0x2234deb: mov    r14,rax
    0x2234dee: mov    rdi,rbx
    0x2234df1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234df6: mov    rdi,r14
    0x2234df9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234dc0";
}
// XP2 pending 0x227bfa0
GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement() {
    /* XP2 assembly
    0x227bfa0: push   rbx
    0x227bfa1: mov    rbx,rdi
    0x227bfa4: mov    rax,QWORD PTR [rip+0x189bacd]        # 3b17a78 <vtable for GameCore::Definition::Feature_UnitMovement+0xf2b50>
    0x227bfab: add    rax,0x10
    0x227bfaf: mov    QWORD PTR [rbx],rax
    0x227bfb2: lea    rdi,[rbx+0x20]
    0x227bfb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bfbb: mov    rdi,rbx
    0x227bfbe: pop    rbx
    0x227bfbf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bfa0";
}
// XP2 pending 0x227bfd0
GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement() {
    /* XP2 assembly
    0x227bfd0: push   rbx
    0x227bfd1: mov    rbx,rdi
    0x227bfd4: call   1e90220 <GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement()@plt>
    0x227bfd9: mov    rdi,rbx
    0x227bfdc: pop    rbx
    0x227bfdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bfd0";
}
// XP2 pending 0x22932a0
int32 GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22932a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22932a3: ret
    */
    throw "TODO: reconstruct 0x22932a0";
}
// XP2 pending 0x2234e00
void GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2234e00: mov    DWORD PTR [rdi+0x10],esi
    0x2234e03: ret
    */
    throw "TODO: reconstruct 0x2234e00";
}
// XP2 pending 0x22cc240
void GameCore::Definition::Feature_UnitMovement::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cc240: mov    DWORD PTR [rdi+0x14],esi
    0x22cc243: ret
    */
    throw "TODO: reconstruct 0x22cc240";
}
// XP2 pending 0x22cc770
uint32 GameCore::Definition::Feature_UnitMovement::GetTypeHash() const {
    /* XP2 assembly
    0x22cc770: mov    eax,DWORD PTR [rdi+0x18]
    0x22cc773: ret
    */
    throw "TODO: reconstruct 0x22cc770";
}
// XP2 pending 0x231c000
const char * GameCore::Definition::Feature_UnitMovement::GetTypeName() const {
    /* XP2 assembly
    0x231c000: add    rdi,0x20
    0x231c004: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c000";
}
// XP2 pending 0x2234e10
void GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    /* XP2 assembly
    0x2234e10: mov    al,BYTE PTR [rdi+0x28]
    0x2234e13: and    al,0xfe
    0x2234e15: or     al,sil
    0x2234e18: mov    BYTE PTR [rdi+0x28],al
    0x2234e1b: ret
    */
    throw "TODO: reconstruct 0x2234e10";
}
// XP2 pending 0x2234e20
void GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    /* XP2 assembly
    0x2234e20: mov    al,BYTE PTR [rdi+0x28]
    0x2234e23: add    sil,sil
    0x2234e26: and    al,0xfd
    0x2234e28: or     al,sil
    0x2234e2b: mov    BYTE PTR [rdi+0x28],al
    0x2234e2e: ret
    */
    throw "TODO: reconstruct 0x2234e20";
}
// XP2 pending 0x21f9570
void GameCore::Definition::Feature_UnitMovement::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9570: push   r14
    0x21f9572: push   rbx
    0x21f9573: push   rax
    0x21f9574: mov    rbx,rsi
    0x21f9577: mov    r14,rdi
    0x21f957a: lea    rdi,[r14+0x20]
    0x21f957e: test   rbx,rbx
    0x21f9581: je     21f9595
    0x21f9583: mov    rsi,rbx
    0x21f9586: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f958b: mov    rdi,rbx
    0x21f958e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9593: jmp    21f959c
    0x21f9595: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f959a: xor    eax,eax
    0x21f959c: mov    DWORD PTR [r14+0x18],eax
    0x21f95a0: add    rsp,0x8
    0x21f95a4: pop    rbx
    0x21f95a5: pop    r14
    0x21f95a7: ret
    */
    throw "TODO: reconstruct 0x21f9570";
}
// XP2 pending 0x231bfd0
void GameCore::Definition::Feature_UnitMovement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bfd0: push   r14
    0x231bfd2: push   rbx
    0x231bfd3: push   rax
    0x231bfd4: mov    r14,rsi
    0x231bfd7: mov    rbx,rdi
    0x231bfda: call   1ef7fb0 <GameCore::Definition::Feature_UnitMovement::GetTypeName() const@plt>
    0x231bfdf: mov    rdi,rbx
    0x231bfe2: mov    rsi,r14
    0x231bfe5: mov    rdx,rax
    0x231bfe8: add    rsp,0x8
    0x231bfec: pop    rbx
    0x231bfed: pop    r14
    0x231bfef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bfd0";
}
#endif // XP2 scaffold
