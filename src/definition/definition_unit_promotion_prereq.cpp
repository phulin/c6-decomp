
#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereq
// XP2 pending 0x22767c0
GameCore::Definition::UnitPromotionPrereq::UnitPromotionPrereq() {
    /* XP2 assembly
    0x22767c0: push   r15
    0x22767c2: push   r14
    0x22767c4: push   rbx
    0x22767c5: mov    rbx,rdi
    0x22767c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22767cd: mov    rax,QWORD PTR [rip+0x18a10c4]        # 3b17898 <vtable for GameCore::Definition::UnitPromotionPrereq+0xef7f0>
    0x22767d4: add    rax,0x10
    0x22767d8: mov    QWORD PTR [rbx],rax
    0x22767db: lea    r14,[rbx+0x18]
    0x22767df: mov    rdi,r14
    0x22767e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22767e7: lea    rdi,[rbx+0x20]
    0x22767eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22767f0: pop    rbx
    0x22767f1: pop    r14
    0x22767f3: pop    r15
    0x22767f5: ret
    0x22767f6: mov    r15,rax
    0x22767f9: mov    rdi,r14
    0x22767fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276801: jmp    2276806
    0x2276803: mov    r15,rax
    0x2276806: mov    rdi,rbx
    0x2276809: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227680e: mov    rdi,r15
    0x2276811: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22767c0";
}
// XP2 pending 0x2281940
GameCore::Definition::UnitPromotionPrereq::~UnitPromotionPrereq() {
    /* XP2 assembly
    0x2281940: push   rbx
    0x2281941: mov    rbx,rdi
    0x2281944: mov    rax,QWORD PTR [rip+0x1895f4d]        # 3b17898 <vtable for GameCore::Definition::UnitPromotionPrereq+0xef7f0>
    0x228194b: add    rax,0x10
    0x228194f: mov    QWORD PTR [rbx],rax
    0x2281952: lea    rdi,[rbx+0x20]
    0x2281956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228195b: lea    rdi,[rbx+0x18]
    0x228195f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281964: mov    rdi,rbx
    0x2281967: pop    rbx
    0x2281968: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281940";
}
// XP2 pending 0x2281970
GameCore::Definition::UnitPromotionPrereq::~UnitPromotionPrereq() {
    /* XP2 assembly
    0x2281970: push   rbx
    0x2281971: mov    rbx,rdi
    0x2281974: call   1ebe940 <GameCore::Definition::UnitPromotionPrereq::~UnitPromotionPrereq()@plt>
    0x2281979: mov    rdi,rbx
    0x228197c: pop    rbx
    0x228197d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281970";
}
// XP2 pending 0x2324f90
int32 GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324f90: mov    eax,DWORD PTR [rdi+0x10]
    0x2324f93: ret
    */
    throw "TODO: reconstruct 0x2324f90";
}
// XP2 pending 0x2276820
void GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276820: mov    DWORD PTR [rdi+0x10],esi
    0x2276823: ret
    */
    throw "TODO: reconstruct 0x2276820";
}
// XP2 pending 0x2315f30
void GameCore::Definition::UnitPromotionPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2315f30: mov    DWORD PTR [rdi+0x14],esi
    0x2315f33: ret
    */
    throw "TODO: reconstruct 0x2315f30";
}
// XP2 pending 0x221dd70
void GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotion(const char * prereqUnitPromotion) {
    /* XP2 assembly
    0x221dd70: add    rdi,0x18
    0x221dd74: test   rsi,rsi
    0x221dd77: je     221dd7e
    0x221dd79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dd7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221dd70";
}
// XP2 pending 0x221dd90
void GameCore::Definition::UnitPromotionPrereq::SetUnitPromotion(const char * unitPromotion) {
    /* XP2 assembly
    0x221dd90: add    rdi,0x20
    0x221dd94: test   rsi,rsi
    0x221dd97: je     221dd9e
    0x221dd99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dd9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221dd90";
}
// XP2 pending 0x2325660
void GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) {
    /* XP2 assembly
    0x2325660: mov    QWORD PTR [rdi+0x28],rsi
    0x2325664: ret
    */
    throw "TODO: reconstruct 0x2325660";
}
// XP2 pending 0x2325690
void GameCore::Definition::UnitPromotionPrereq::SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference) {
    /* XP2 assembly
    0x2325690: mov    QWORD PTR [rdi+0x30],rsi
    0x2325694: ret
    */
    throw "TODO: reconstruct 0x2325690";
}
// XP2 pending 0x231f170
void GameCore::Definition::UnitPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f170: ret
    */
    throw "TODO: reconstruct 0x231f170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqCollectionBuilder
// XP2 pending 0x221ddb0
GameCore::Definition::UnitPromotionPrereq * GameCore::Definition::UnitPromotionPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ddb0: push   r14
    0x221ddb2: push   rbx
    0x221ddb3: push   rax
    0x221ddb4: mov    r14,rdi
    0x221ddb7: mov    edi,0x38
    0x221ddbc: call   1e72570 <operator new(unsigned long)@plt>
    0x221ddc1: mov    rbx,rax
    0x221ddc4: xorps  xmm0,xmm0
    0x221ddc7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221ddcb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221ddcf: movaps XMMWORD PTR [rbx],xmm0
    0x221ddd2: mov    QWORD PTR [rbx+0x30],0x0
    0x221ddda: mov    rdi,rbx
    0x221dddd: call   1e8b100 <GameCore::Definition::UnitPromotionPrereq::UnitPromotionPrereq()@plt>
    0x221dde2: mov    rax,QWORD PTR [r14]
    0x221dde5: xor    esi,esi
    0x221dde7: mov    rdi,r14
    0x221ddea: call   QWORD PTR [rax+0xf8]
    0x221ddf0: mov    rdi,rbx
    0x221ddf3: mov    esi,eax
    0x221ddf5: call   1fa8840 <GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int)@plt>
    0x221ddfa: mov    rax,QWORD PTR [r14]
    0x221ddfd: mov    esi,0x1
    0x221de02: mov    rdi,r14
    0x221de05: call   QWORD PTR [rax+0xe8]
    0x221de0b: mov    rdi,rbx
    0x221de0e: mov    rsi,rax
    0x221de11: call   1f78620 <GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotion(char const*)@plt>
    0x221de16: mov    rax,QWORD PTR [r14]
    0x221de19: mov    esi,0x2
    0x221de1e: mov    rdi,r14
    0x221de21: call   QWORD PTR [rax+0xe8]
    0x221de27: mov    rdi,rbx
    0x221de2a: mov    rsi,rax
    0x221de2d: call   1ef9990 <GameCore::Definition::UnitPromotionPrereq::SetUnitPromotion(char const*)@plt>
    0x221de32: mov    rax,rbx
    0x221de35: add    rsp,0x8
    0x221de39: pop    rbx
    0x221de3a: pop    r14
    0x221de3c: ret
    0x221de3d: mov    r14,rax
    0x221de40: mov    rdi,rbx
    0x221de43: call   1e79f60 <operator delete(void*)@plt>
    0x221de48: mov    rdi,r14
    0x221de4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ddb0";
}
// XP2 pending 0x221de50
const char * GameCore::Definition::UnitPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221de50: lea    rax,[rip+0xc253fe]        # 2e43255 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd635>
    0x221de57: ret
    */
    throw "TODO: reconstruct 0x221de50";
}
// XP2 pending 0x221de60
const char * GameCore::Definition::UnitPromotionPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221de60: lea    rax,[rip+0xc25418]        # 2e4327f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd65f>
    0x221de67: ret
    */
    throw "TODO: reconstruct 0x221de60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder
// XP2 pending 0x2325640
const char * GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325640: lea    rax,[rip+0xb3329c]        # 2e588e3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22cc3>
    0x2325647: ret
    */
    throw "TODO: reconstruct 0x2325640";
}
// XP2 pending 0x2325650
void GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) {
    /* XP2 assembly
    0x2325650: jmp    1f852e0 <GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotionReference(GameCore::Definition::UnitPromotion const*)@plt>
    */
    throw "TODO: reconstruct 0x2325650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder
// XP2 pending 0x2325670
const char * GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325670: lea    rax,[rip+0xb3331e]        # 2e58995 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22d75>
    0x2325677: ret
    */
    throw "TODO: reconstruct 0x2325670";
}
// XP2 pending 0x2325680
void GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference) {
    /* XP2 assembly
    0x2325680: jmp    1eacdc0 <GameCore::Definition::UnitPromotionPrereq::SetUnitPromotionReference(GameCore::Definition::UnitPromotion const*)@plt>
    */
    throw "TODO: reconstruct 0x2325680";
}
#endif // XP2 scaffold
