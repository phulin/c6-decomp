
#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2
// XP2 pending 0x2227820
GameCore::Definition::Building_TourismBomb_XP2::Building_TourismBomb_XP2() {
    /* XP2 assembly
    0x2227820: push   r14
    0x2227822: push   rbx
    0x2227823: push   rax
    0x2227824: mov    rbx,rdi
    0x2227827: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222782c: mov    rax,QWORD PTR [rip+0x18e9a95]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x2227833: add    rax,0x10
    0x2227837: mov    QWORD PTR [rbx],rax
    0x222783a: lea    rdi,[rbx+0x20]
    0x222783e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227843: add    rsp,0x8
    0x2227847: pop    rbx
    0x2227848: pop    r14
    0x222784a: ret
    0x222784b: mov    r14,rax
    0x222784e: mov    rdi,rbx
    0x2227851: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227856: mov    rdi,r14
    0x2227859: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227820";
}
// XP2 pending 0x2279680
GameCore::Definition::Building_TourismBomb_XP2::~Building_TourismBomb_XP2() {
    /* XP2 assembly
    0x2279680: push   rbx
    0x2279681: mov    rbx,rdi
    0x2279684: mov    rax,QWORD PTR [rip+0x1897c3d]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x227968b: add    rax,0x10
    0x227968f: mov    QWORD PTR [rbx],rax
    0x2279692: lea    rdi,[rbx+0x20]
    0x2279696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227969b: mov    rdi,rbx
    0x227969e: pop    rbx
    0x227969f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279680";
}
// XP2 pending 0x22796b0
GameCore::Definition::Building_TourismBomb_XP2::~Building_TourismBomb_XP2() {
    /* XP2 assembly
    0x22796b0: push   rbx
    0x22796b1: mov    rbx,rdi
    0x22796b4: call   1f26c70 <GameCore::Definition::Building_TourismBomb_XP2::~Building_TourismBomb_XP2()@plt>
    0x22796b9: mov    rdi,rbx
    0x22796bc: pop    rbx
    0x22796bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22796b0";
}
// XP2 pending 0x2287b10
int32 GameCore::Definition::Building_TourismBomb_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287b10: mov    eax,DWORD PTR [rdi+0x10]
    0x2287b13: ret
    */
    throw "TODO: reconstruct 0x2287b10";
}
// XP2 pending 0x2227860
void GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2227860: mov    DWORD PTR [rdi+0x10],esi
    0x2227863: ret
    */
    throw "TODO: reconstruct 0x2227860";
}
// XP2 pending 0x22b20f0
void GameCore::Definition::Building_TourismBomb_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b20f0: mov    DWORD PTR [rdi+0x14],esi
    0x22b20f3: ret
    */
    throw "TODO: reconstruct 0x22b20f0";
}
// XP2 pending 0x231b070
const char * GameCore::Definition::Building_TourismBomb_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b070: add    rdi,0x20
    0x231b074: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b070";
}
// XP2 pending 0x21ee260
void GameCore::Definition::Building_TourismBomb_XP2::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee260: push   r14
    0x21ee262: push   rbx
    0x21ee263: push   rax
    0x21ee264: mov    rbx,rsi
    0x21ee267: mov    r14,rdi
    0x21ee26a: lea    rdi,[r14+0x20]
    0x21ee26e: test   rbx,rbx
    0x21ee271: je     21ee285
    0x21ee273: mov    rsi,rbx
    0x21ee276: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee27b: mov    rdi,rbx
    0x21ee27e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee283: jmp    21ee28c
    0x21ee285: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee28a: xor    eax,eax
    0x21ee28c: mov    DWORD PTR [r14+0x18],eax
    0x21ee290: add    rsp,0x8
    0x21ee294: pop    rbx
    0x21ee295: pop    r14
    0x21ee297: ret
    */
    throw "TODO: reconstruct 0x21ee260";
}
// XP2 pending 0x2227870
void GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int32 tourismBombValue) {
    /* XP2 assembly
    0x2227870: mov    DWORD PTR [rdi+0x1c],esi
    0x2227873: ret
    */
    throw "TODO: reconstruct 0x2227870";
}
// XP2 pending 0x2287b30
void GameCore::Definition::Building_TourismBomb_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b30: mov    QWORD PTR [rdi+0x28],rsi
    0x2287b34: ret
    */
    throw "TODO: reconstruct 0x2287b30";
}
// XP2 pending 0x231b040
void GameCore::Definition::Building_TourismBomb_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b040: push   r14
    0x231b042: push   rbx
    0x231b043: push   rax
    0x231b044: mov    r14,rsi
    0x231b047: mov    rbx,rdi
    0x231b04a: call   1f0beb0 <GameCore::Definition::Building_TourismBomb_XP2::GetTypeName() const@plt>
    0x231b04f: mov    rdi,rbx
    0x231b052: mov    rsi,r14
    0x231b055: mov    rdx,rax
    0x231b058: add    rsp,0x8
    0x231b05c: pop    rbx
    0x231b05d: pop    r14
    0x231b05f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder
// XP2 pending 0x2287ae0
const char * GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287ae0: lea    rax,[rip+0xbbf8ec]        # 2e473d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x117b3>
    0x2287ae7: ret
    */
    throw "TODO: reconstruct 0x2287ae0";
}
// XP2 pending 0x2287b20
void GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * building_TourismBomb_XP2, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b20: jmp    1e81af0 <GameCore::Definition::Building_TourismBomb_XP2::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder
// XP2 pending 0x21ee2a0
GameCore::Definition::Building_TourismBomb_XP2 * GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee2a0: push   r14
    0x21ee2a2: push   rbx
    0x21ee2a3: push   rax
    0x21ee2a4: mov    r14,rdi
    0x21ee2a7: mov    edi,0x30
    0x21ee2ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee2b1: mov    rbx,rax
    0x21ee2b4: xorps  xmm0,xmm0
    0x21ee2b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee2bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee2bf: movaps XMMWORD PTR [rbx],xmm0
    0x21ee2c2: mov    rdi,rbx
    0x21ee2c5: call   1f39d10 <GameCore::Definition::Building_TourismBomb_XP2::Building_TourismBomb_XP2()@plt>
    0x21ee2ca: mov    rax,QWORD PTR [r14]
    0x21ee2cd: xor    esi,esi
    0x21ee2cf: mov    rdi,r14
    0x21ee2d2: call   QWORD PTR [rax+0xf8]
    0x21ee2d8: mov    rdi,rbx
    0x21ee2db: mov    esi,eax
    0x21ee2dd: call   1e8dde0 <GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int)@plt>
    0x21ee2e2: mov    rax,QWORD PTR [r14]
    0x21ee2e5: mov    esi,0x1
    0x21ee2ea: mov    rdi,r14
    0x21ee2ed: call   QWORD PTR [rax+0xe8]
    0x21ee2f3: mov    rdi,rbx
    0x21ee2f6: mov    rsi,rax
    0x21ee2f9: call   1f89060 <GameCore::Definition::Building_TourismBomb_XP2::SetBuildingType(char const*)@plt>
    0x21ee2fe: mov    rax,QWORD PTR [r14]
    0x21ee301: mov    esi,0x2
    0x21ee306: mov    rdi,r14
    0x21ee309: call   QWORD PTR [rax+0xf8]
    0x21ee30f: mov    rdi,rbx
    0x21ee312: mov    esi,eax
    0x21ee314: call   1ed8d20 <GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int)@plt>
    0x21ee319: mov    rax,rbx
    0x21ee31c: add    rsp,0x8
    0x21ee320: pop    rbx
    0x21ee321: pop    r14
    0x21ee323: ret
    0x21ee324: mov    r14,rax
    0x21ee327: mov    rdi,rbx
    0x21ee32a: call   1e79f60 <operator delete(void*)@plt>
    0x21ee32f: mov    rdi,r14
    0x21ee332: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee2a0";
}
// XP2 pending 0x21ee340
const char * GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee340: lea    rax,[rip+0xc495d4]        # 2e3791b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cfb>
    0x21ee347: ret
    */
    throw "TODO: reconstruct 0x21ee340";
}
// XP2 pending 0x21ee350
const char * GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee350: lea    rax,[rip+0xc495f3]        # 2e3794a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d2a>
    0x21ee357: ret
    */
    throw "TODO: reconstruct 0x21ee350";
}
#endif // XP2 scaffold
