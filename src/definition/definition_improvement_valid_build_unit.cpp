
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnit
// XP2 pending 0x223c950
GameCore::Definition::Improvement_ValidBuildUnit::Improvement_ValidBuildUnit() {
    /* XP2 assembly
    0x223c950: push   r15
    0x223c952: push   r14
    0x223c954: push   rbx
    0x223c955: mov    rbx,rdi
    0x223c958: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c95d: mov    rax,QWORD PTR [rip+0x18cf7ec]        # 3b0c150 <vtable for GameCore::Definition::Improvement_ValidBuildUnit+0xe6568>
    0x223c964: add    rax,0x10
    0x223c968: mov    QWORD PTR [rbx],rax
    0x223c96b: lea    r14,[rbx+0x18]
    0x223c96f: mov    rdi,r14
    0x223c972: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c977: lea    rdi,[rbx+0x20]
    0x223c97b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c980: pop    rbx
    0x223c981: pop    r14
    0x223c983: pop    r15
    0x223c985: ret
    0x223c986: mov    r15,rax
    0x223c989: mov    rdi,r14
    0x223c98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c991: jmp    223c996
    0x223c993: mov    r15,rax
    0x223c996: mov    rdi,rbx
    0x223c999: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c99e: mov    rdi,r15
    0x223c9a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c950";
}
// XP2 pending 0x227d870
GameCore::Definition::Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit() {
    /* XP2 assembly
    0x227d870: push   rbx
    0x227d871: mov    rbx,rdi
    0x227d874: mov    rax,QWORD PTR [rip+0x188e8d5]        # 3b0c150 <vtable for GameCore::Definition::Improvement_ValidBuildUnit+0xe6568>
    0x227d87b: add    rax,0x10
    0x227d87f: mov    QWORD PTR [rbx],rax
    0x227d882: lea    rdi,[rbx+0x20]
    0x227d886: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d88b: lea    rdi,[rbx+0x18]
    0x227d88f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d894: mov    rdi,rbx
    0x227d897: pop    rbx
    0x227d898: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d870";
}
// XP2 pending 0x227d8a0
GameCore::Definition::Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit() {
    /* XP2 assembly
    0x227d8a0: push   rbx
    0x227d8a1: mov    rbx,rdi
    0x227d8a4: call   1f5a680 <GameCore::Definition::Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit()@plt>
    0x227d8a9: mov    rdi,rbx
    0x227d8ac: pop    rbx
    0x227d8ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d8a0";
}
// XP2 pending 0x2297f70
int32 GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297f70: mov    eax,DWORD PTR [rdi+0x10]
    0x2297f73: ret
    */
    throw "TODO: reconstruct 0x2297f70";
}
// XP2 pending 0x223c9b0
void GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223c9b0: mov    DWORD PTR [rdi+0x10],esi
    0x223c9b3: ret
    */
    throw "TODO: reconstruct 0x223c9b0";
}
// XP2 pending 0x22dfff0
void GameCore::Definition::Improvement_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dfff0: mov    DWORD PTR [rdi+0x14],esi
    0x22dfff3: ret
    */
    throw "TODO: reconstruct 0x22dfff0";
}
// XP2 pending 0x223c9c0
void GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) {
    /* XP2 assembly
    0x223c9c0: mov    al,BYTE PTR [rdi+0x28]
    0x223c9c3: and    al,0xfe
    0x223c9c5: or     al,sil
    0x223c9c8: mov    BYTE PTR [rdi+0x28],al
    0x223c9cb: ret
    */
    throw "TODO: reconstruct 0x223c9c0";
}
// XP2 pending 0x2200780
void GameCore::Definition::Improvement_ValidBuildUnit::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200780: add    rdi,0x18
    0x2200784: test   rsi,rsi
    0x2200787: je     220078e
    0x2200789: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220078e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200780";
}
// XP2 pending 0x22007a0
void GameCore::Definition::Improvement_ValidBuildUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x22007a0: add    rdi,0x20
    0x22007a4: test   rsi,rsi
    0x22007a7: je     22007ae
    0x22007a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22007ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22007a0";
}
// XP2 pending 0x223c9d0
void GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) {
    /* XP2 assembly
    0x223c9d0: mov    al,BYTE PTR [rdi+0x28]
    0x223c9d3: add    sil,sil
    0x223c9d6: and    al,0xfd
    0x223c9d8: or     al,sil
    0x223c9db: mov    BYTE PTR [rdi+0x28],al
    0x223c9de: ret
    */
    throw "TODO: reconstruct 0x223c9d0";
}
// XP2 pending 0x2298d80
void GameCore::Definition::Improvement_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2298d80: mov    QWORD PTR [rdi+0x30],rsi
    0x2298d84: ret
    */
    throw "TODO: reconstruct 0x2298d80";
}
// XP2 pending 0x231cb50
void GameCore::Definition::Improvement_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb50: ret
    */
    throw "TODO: reconstruct 0x231cb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder
// XP2 pending 0x22007c0
GameCore::Definition::Improvement_ValidBuildUnit * GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22007c0: push   r14
    0x22007c2: push   rbx
    0x22007c3: push   rax
    0x22007c4: mov    r14,rdi
    0x22007c7: mov    edi,0x38
    0x22007cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22007d1: mov    rbx,rax
    0x22007d4: xorps  xmm0,xmm0
    0x22007d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22007db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22007df: movaps XMMWORD PTR [rbx],xmm0
    0x22007e2: mov    QWORD PTR [rbx+0x30],0x0
    0x22007ea: mov    rdi,rbx
    0x22007ed: call   1ed9790 <GameCore::Definition::Improvement_ValidBuildUnit::Improvement_ValidBuildUnit()@plt>
    0x22007f2: mov    rax,QWORD PTR [r14]
    0x22007f5: xor    esi,esi
    0x22007f7: mov    rdi,r14
    0x22007fa: call   QWORD PTR [rax+0xf8]
    0x2200800: mov    rdi,rbx
    0x2200803: mov    esi,eax
    0x2200805: call   1e49c30 <GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int)@plt>
    0x220080a: mov    rax,QWORD PTR [r14]
    0x220080d: mov    esi,0x1
    0x2200812: mov    rdi,r14
    0x2200815: call   QWORD PTR [rax+0xf0]
    0x220081b: movzx  esi,al
    0x220081e: mov    rdi,rbx
    0x2200821: call   1faccd0 <GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool)@plt>
    0x2200826: mov    rax,QWORD PTR [r14]
    0x2200829: mov    esi,0x2
    0x220082e: mov    rdi,r14
    0x2200831: call   QWORD PTR [rax+0xe8]
    0x2200837: mov    rdi,rbx
    0x220083a: mov    rsi,rax
    0x220083d: call   1e6c370 <GameCore::Definition::Improvement_ValidBuildUnit::SetImprovementType(char const*)@plt>
    0x2200842: mov    rax,QWORD PTR [r14]
    0x2200845: mov    esi,0x3
    0x220084a: mov    rdi,r14
    0x220084d: call   QWORD PTR [rax+0xe8]
    0x2200853: mov    rdi,rbx
    0x2200856: mov    rsi,rax
    0x2200859: call   1fb2ce0 <GameCore::Definition::Improvement_ValidBuildUnit::SetUnitType(char const*)@plt>
    0x220085e: mov    rax,QWORD PTR [r14]
    0x2200861: mov    esi,0x4
    0x2200866: mov    rdi,r14
    0x2200869: call   QWORD PTR [rax+0xf0]
    0x220086f: movzx  esi,al
    0x2200872: mov    rdi,rbx
    0x2200875: call   1edb4d0 <GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool)@plt>
    0x220087a: mov    rax,rbx
    0x220087d: add    rsp,0x8
    0x2200881: pop    rbx
    0x2200882: pop    r14
    0x2200884: ret
    0x2200885: mov    r14,rax
    0x2200888: mov    rdi,rbx
    0x220088b: call   1e79f60 <operator delete(void*)@plt>
    0x2200890: mov    rdi,r14
    0x2200893: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22007c0";
}
// XP2 pending 0x22008a0
const char * GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22008a0: lea    rax,[rip+0xc3cc3b]        # 2e3d4e2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x78c2>
    0x22008a7: ret
    */
    throw "TODO: reconstruct 0x22008a0";
}
// XP2 pending 0x22008b0
const char * GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22008b0: lea    rax,[rip+0xc3cc5c]        # 2e3d513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x78f3>
    0x22008b7: ret
    */
    throw "TODO: reconstruct 0x22008b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder
// XP2 pending 0x2298d40
const char * GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298d40: lea    rax,[rip+0xbb7420]        # 2e50167 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a547>
    0x2298d47: ret
    */
    throw "TODO: reconstruct 0x2298d40";
}
// XP2 pending 0x2298d70
void GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2298d70: jmp    1e78af0 <GameCore::Definition::Improvement_ValidBuildUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2298d70";
}
#endif // XP2 scaffold
