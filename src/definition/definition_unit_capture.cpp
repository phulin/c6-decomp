
#if 0 // XP2 scaffold
// GameCore::Definition::UnitCapture
// XP2 pending 0x2275680
GameCore::Definition::UnitCapture::UnitCapture() {
    /* XP2 assembly
    0x2275680: push   r15
    0x2275682: push   r14
    0x2275684: push   rbx
    0x2275685: mov    rbx,rdi
    0x2275688: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227568d: mov    rax,QWORD PTR [rip+0x18987d4]        # 3b0de68 <vtable for GameCore::Definition::UnitCapture+0xe5f40>
    0x2275694: add    rax,0x10
    0x2275698: mov    QWORD PTR [rbx],rax
    0x227569b: lea    r14,[rbx+0x18]
    0x227569f: mov    rdi,r14
    0x22756a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22756a7: lea    rdi,[rbx+0x20]
    0x22756ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22756b0: pop    rbx
    0x22756b1: pop    r14
    0x22756b3: pop    r15
    0x22756b5: ret
    0x22756b6: mov    r15,rax
    0x22756b9: mov    rdi,r14
    0x22756bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22756c1: jmp    22756c6
    0x22756c3: mov    r15,rax
    0x22756c6: mov    rdi,rbx
    0x22756c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22756ce: mov    rdi,r15
    0x22756d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275680";
}
// XP2 pending 0x22815d0
GameCore::Definition::UnitCapture::~UnitCapture() {
    /* XP2 assembly
    0x22815d0: push   rbx
    0x22815d1: mov    rbx,rdi
    0x22815d4: mov    rax,QWORD PTR [rip+0x188c88d]        # 3b0de68 <vtable for GameCore::Definition::UnitCapture+0xe5f40>
    0x22815db: add    rax,0x10
    0x22815df: mov    QWORD PTR [rbx],rax
    0x22815e2: lea    rdi,[rbx+0x20]
    0x22815e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22815eb: lea    rdi,[rbx+0x18]
    0x22815ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22815f4: mov    rdi,rbx
    0x22815f7: pop    rbx
    0x22815f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22815d0";
}
// XP2 pending 0x2281600
GameCore::Definition::UnitCapture::~UnitCapture() {
    /* XP2 assembly
    0x2281600: push   rbx
    0x2281601: mov    rbx,rdi
    0x2281604: call   1e6a810 <GameCore::Definition::UnitCapture::~UnitCapture()@plt>
    0x2281609: mov    rdi,rbx
    0x228160c: pop    rbx
    0x228160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281600";
}
// XP2 pending 0x2324030
int32 GameCore::Definition::UnitCapture::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324030: mov    eax,DWORD PTR [rdi+0x10]
    0x2324033: ret
    */
    throw "TODO: reconstruct 0x2324030";
}
// XP2 pending 0x22756e0
void GameCore::Definition::UnitCapture::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22756e0: mov    DWORD PTR [rdi+0x10],esi
    0x22756e3: ret
    */
    throw "TODO: reconstruct 0x22756e0";
}
// XP2 pending 0x2313380
void GameCore::Definition::UnitCapture::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2313380: mov    DWORD PTR [rdi+0x14],esi
    0x2313383: ret
    */
    throw "TODO: reconstruct 0x2313380";
}
// XP2 pending 0x221c7f0
void GameCore::Definition::UnitCapture::SetBecomesUnitType(const char * becomesUnitType) {
    /* XP2 assembly
    0x221c7f0: add    rdi,0x18
    0x221c7f4: test   rsi,rsi
    0x221c7f7: je     221c7fe
    0x221c7f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c7fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c7f0";
}
// XP2 pending 0x221c810
void GameCore::Definition::UnitCapture::SetCapturedUnitType(const char * capturedUnitType) {
    /* XP2 assembly
    0x221c810: add    rdi,0x20
    0x221c814: test   rsi,rsi
    0x221c817: je     221c81e
    0x221c819: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c81e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c810";
}
// XP2 pending 0x2324dd0
void GameCore::Definition::UnitCapture::SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference) {
    /* XP2 assembly
    0x2324dd0: mov    QWORD PTR [rdi+0x28],rsi
    0x2324dd4: ret
    */
    throw "TODO: reconstruct 0x2324dd0";
}
// XP2 pending 0x231ef80
void GameCore::Definition::UnitCapture::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ef80: ret
    */
    throw "TODO: reconstruct 0x231ef80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder
// XP2 pending 0x2324db0
const char * GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324db0: lea    rax,[rip+0xb33506]        # 2e582bd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2269d>
    0x2324db7: ret
    */
    throw "TODO: reconstruct 0x2324db0";
}
// XP2 pending 0x2324dc0
void GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference) {
    /* XP2 assembly
    0x2324dc0: jmp    1ef24f0 <GameCore::Definition::UnitCapture::SetBecomeUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2324dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureCollectionBuilder
// XP2 pending 0x221c830
GameCore::Definition::UnitCapture * GameCore::Definition::UnitCaptureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c830: push   r14
    0x221c832: push   rbx
    0x221c833: push   rax
    0x221c834: mov    r14,rdi
    0x221c837: mov    edi,0x30
    0x221c83c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c841: mov    rbx,rax
    0x221c844: xorps  xmm0,xmm0
    0x221c847: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221c84b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c84f: movaps XMMWORD PTR [rbx],xmm0
    0x221c852: mov    rdi,rbx
    0x221c855: call   1ee07a0 <GameCore::Definition::UnitCapture::UnitCapture()@plt>
    0x221c85a: mov    rax,QWORD PTR [r14]
    0x221c85d: xor    esi,esi
    0x221c85f: mov    rdi,r14
    0x221c862: call   QWORD PTR [rax+0xf8]
    0x221c868: mov    rdi,rbx
    0x221c86b: mov    esi,eax
    0x221c86d: call   1ee1490 <GameCore::Definition::UnitCapture::SetDatabaseRowId(int)@plt>
    0x221c872: mov    rax,QWORD PTR [r14]
    0x221c875: mov    esi,0x1
    0x221c87a: mov    rdi,r14
    0x221c87d: call   QWORD PTR [rax+0xe8]
    0x221c883: mov    rdi,rbx
    0x221c886: mov    rsi,rax
    0x221c889: call   1f24780 <GameCore::Definition::UnitCapture::SetBecomesUnitType(char const*)@plt>
    0x221c88e: mov    rax,QWORD PTR [r14]
    0x221c891: mov    esi,0x2
    0x221c896: mov    rdi,r14
    0x221c899: call   QWORD PTR [rax+0xe8]
    0x221c89f: mov    rdi,rbx
    0x221c8a2: mov    rsi,rax
    0x221c8a5: call   1f954e0 <GameCore::Definition::UnitCapture::SetCapturedUnitType(char const*)@plt>
    0x221c8aa: mov    rax,rbx
    0x221c8ad: add    rsp,0x8
    0x221c8b1: pop    rbx
    0x221c8b2: pop    r14
    0x221c8b4: ret
    0x221c8b5: mov    r14,rax
    0x221c8b8: mov    rdi,rbx
    0x221c8bb: call   1e79f60 <operator delete(void*)@plt>
    0x221c8c0: mov    rdi,r14
    0x221c8c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c830";
}
// XP2 pending 0x221c8d0
const char * GameCore::Definition::UnitCaptureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c8d0: lea    rax,[rip+0xc2651f]        # 2e42df6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd1d6>
    0x221c8d7: ret
    */
    throw "TODO: reconstruct 0x221c8d0";
}
// XP2 pending 0x221c8e0
const char * GameCore::Definition::UnitCaptureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c8e0: lea    rax,[rip+0xc26531]        # 2e42e18 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd1f8>
    0x221c8e7: ret
    */
    throw "TODO: reconstruct 0x221c8e0";
}
#endif // XP2 scaffold
