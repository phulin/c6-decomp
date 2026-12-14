
#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPoint
// XP2 pending 0x22270b0
GameCore::Definition::Building_GreatPersonPoint::Building_GreatPersonPoint() {
    /* XP2 assembly
    0x22270b0: push   r15
    0x22270b2: push   r14
    0x22270b4: push   rbx
    0x22270b5: mov    rbx,rdi
    0x22270b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22270bd: mov    rax,QWORD PTR [rip+0x18e4e3c]        # 3b0bf00 <vtable for GameCore::Definition::Building_GreatPersonPoint+0xe8258>
    0x22270c4: add    rax,0x10
    0x22270c8: mov    QWORD PTR [rbx],rax
    0x22270cb: lea    r14,[rbx+0x20]
    0x22270cf: mov    rdi,r14
    0x22270d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22270d7: lea    rdi,[rbx+0x28]
    0x22270db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22270e0: pop    rbx
    0x22270e1: pop    r14
    0x22270e3: pop    r15
    0x22270e5: ret
    0x22270e6: mov    r15,rax
    0x22270e9: mov    rdi,r14
    0x22270ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22270f1: jmp    22270f6
    0x22270f3: mov    r15,rax
    0x22270f6: mov    rdi,rbx
    0x22270f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22270fe: mov    rdi,r15
    0x2227101: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22270b0";
}
// XP2 pending 0x2279540
GameCore::Definition::Building_GreatPersonPoint::~Building_GreatPersonPoint() {
    /* XP2 assembly
    0x2279540: push   rbx
    0x2279541: mov    rbx,rdi
    0x2279544: mov    rax,QWORD PTR [rip+0x18929b5]        # 3b0bf00 <vtable for GameCore::Definition::Building_GreatPersonPoint+0xe8258>
    0x227954b: add    rax,0x10
    0x227954f: mov    QWORD PTR [rbx],rax
    0x2279552: lea    rdi,[rbx+0x28]
    0x2279556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227955b: lea    rdi,[rbx+0x20]
    0x227955f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279564: mov    rdi,rbx
    0x2279567: pop    rbx
    0x2279568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279540";
}
// XP2 pending 0x2279570
GameCore::Definition::Building_GreatPersonPoint::~Building_GreatPersonPoint() {
    /* XP2 assembly
    0x2279570: push   rbx
    0x2279571: mov    rbx,rdi
    0x2279574: call   1ec3ca0 <GameCore::Definition::Building_GreatPersonPoint::~Building_GreatPersonPoint()@plt>
    0x2279579: mov    rdi,rbx
    0x227957c: pop    rbx
    0x227957d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279570";
}
// XP2 pending 0x2284dd0
int32 GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284dd0: mov    eax,DWORD PTR [rdi+0x10]
    0x2284dd3: ret
    */
    throw "TODO: reconstruct 0x2284dd0";
}
// XP2 pending 0x2227110
void GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2227110: mov    DWORD PTR [rdi+0x10],esi
    0x2227113: ret
    */
    throw "TODO: reconstruct 0x2227110";
}
// XP2 pending 0x22b17d0
void GameCore::Definition::Building_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b17d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b17d3: ret
    */
    throw "TODO: reconstruct 0x22b17d0";
}
// XP2 pending 0x21edcf0
void GameCore::Definition::Building_GreatPersonPoint::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21edcf0: add    rdi,0x20
    0x21edcf4: test   rsi,rsi
    0x21edcf7: je     21edcfe
    0x21edcf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edcfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21edcf0";
}
// XP2 pending 0x21edd10
void GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21edd10: add    rdi,0x28
    0x21edd14: test   rsi,rsi
    0x21edd17: je     21edd1e
    0x21edd19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edd1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21edd10";
}
// XP2 pending 0x2227120
void GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    /* XP2 assembly
    0x2227120: mov    DWORD PTR [rdi+0x18],esi
    0x2227123: ret
    */
    throw "TODO: reconstruct 0x2227120";
}
// XP2 pending 0x2287610
void GameCore::Definition::Building_GreatPersonPoint::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287610: mov    QWORD PTR [rdi+0x30],rsi
    0x2287614: ret
    */
    throw "TODO: reconstruct 0x2287610";
}
// XP2 pending 0x22876a0
void GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x22876a0: mov    QWORD PTR [rdi+0x38],rsi
    0x22876a4: ret
    */
    throw "TODO: reconstruct 0x22876a0";
}
// XP2 pending 0x231b010
void GameCore::Definition::Building_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b010: ret
    */
    throw "TODO: reconstruct 0x231b010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder
// XP2 pending 0x22875d0
const char * GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22875d0: lea    rax,[rip+0xbbf9f3]        # 2e46fca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x113aa>
    0x22875d7: ret
    */
    throw "TODO: reconstruct 0x22875d0";
}
// XP2 pending 0x2287600
void GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287600: jmp    1f14560 <GameCore::Definition::Building_GreatPersonPoint::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointCollectionBuilder
// XP2 pending 0x21edd30
GameCore::Definition::Building_GreatPersonPoint * GameCore::Definition::Building_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edd30: push   r14
    0x21edd32: push   rbx
    0x21edd33: push   rax
    0x21edd34: mov    r14,rdi
    0x21edd37: mov    edi,0x40
    0x21edd3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21edd41: mov    rbx,rax
    0x21edd44: xorps  xmm0,xmm0
    0x21edd47: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21edd4b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edd4f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edd53: movaps XMMWORD PTR [rbx],xmm0
    0x21edd56: mov    rdi,rbx
    0x21edd59: call   1ee03b0 <GameCore::Definition::Building_GreatPersonPoint::Building_GreatPersonPoint()@plt>
    0x21edd5e: mov    rax,QWORD PTR [r14]
    0x21edd61: xor    esi,esi
    0x21edd63: mov    rdi,r14
    0x21edd66: call   QWORD PTR [rax+0xf8]
    0x21edd6c: mov    rdi,rbx
    0x21edd6f: mov    esi,eax
    0x21edd71: call   1ea2a40 <GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21edd76: mov    rax,QWORD PTR [r14]
    0x21edd79: mov    esi,0x1
    0x21edd7e: mov    rdi,r14
    0x21edd81: call   QWORD PTR [rax+0xe8]
    0x21edd87: mov    rdi,rbx
    0x21edd8a: mov    rsi,rax
    0x21edd8d: call   1e23ed0 <GameCore::Definition::Building_GreatPersonPoint::SetBuildingType(char const*)@plt>
    0x21edd92: mov    rax,QWORD PTR [r14]
    0x21edd95: mov    esi,0x2
    0x21edd9a: mov    rdi,r14
    0x21edd9d: call   QWORD PTR [rax+0xe8]
    0x21edda3: mov    rdi,rbx
    0x21edda6: mov    rsi,rax
    0x21edda9: call   1fb3ba0 <GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21eddae: mov    rax,QWORD PTR [r14]
    0x21eddb1: mov    esi,0x3
    0x21eddb6: mov    rdi,r14
    0x21eddb9: call   QWORD PTR [rax+0xf8]
    0x21eddbf: mov    rdi,rbx
    0x21eddc2: mov    esi,eax
    0x21eddc4: call   1f4c500 <GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21eddc9: mov    rax,rbx
    0x21eddcc: add    rsp,0x8
    0x21eddd0: pop    rbx
    0x21eddd1: pop    r14
    0x21eddd3: ret
    0x21eddd4: mov    r14,rax
    0x21eddd7: mov    rdi,rbx
    0x21eddda: call   1e79f60 <operator delete(void*)@plt>
    0x21edddf: mov    rdi,r14
    0x21edde2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21edd30";
}
// XP2 pending 0x21eddf0
const char * GameCore::Definition::Building_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eddf0: lea    rax,[rip+0xc49886]        # 2e3767d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a5d>
    0x21eddf7: ret
    */
    throw "TODO: reconstruct 0x21eddf0";
}
// XP2 pending 0x21ede00
const char * GameCore::Definition::Building_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ede00: lea    rax,[rip+0xc498a6]        # 2e376ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a8d>
    0x21ede07: ret
    */
    throw "TODO: reconstruct 0x21ede00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x2287620
const char * GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287620: lea    rax,[rip+0xbbfa4a]        # 2e47071 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11451>
    0x2287627: ret
    */
    throw "TODO: reconstruct 0x2287620";
}
// XP2 pending 0x2287680
void GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2287680: jmp    1e47010 <GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2287680";
}
#endif // XP2 scaffold
