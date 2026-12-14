
#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplace
// XP2 pending 0x2226c40
GameCore::Definition::BuildingReplace::BuildingReplace() {
    /* XP2 assembly
    0x2226c40: push   r15
    0x2226c42: push   r14
    0x2226c44: push   rbx
    0x2226c45: mov    rbx,rdi
    0x2226c48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226c4d: mov    rax,QWORD PTR [rip+0x18f403c]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x2226c54: add    rax,0x10
    0x2226c58: mov    QWORD PTR [rbx],rax
    0x2226c5b: lea    r14,[rbx+0x20]
    0x2226c5f: mov    rdi,r14
    0x2226c62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c67: lea    rdi,[rbx+0x28]
    0x2226c6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c70: pop    rbx
    0x2226c71: pop    r14
    0x2226c73: pop    r15
    0x2226c75: ret
    0x2226c76: mov    r15,rax
    0x2226c79: mov    rdi,r14
    0x2226c7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226c81: jmp    2226c86
    0x2226c83: mov    r15,rax
    0x2226c86: mov    rdi,rbx
    0x2226c89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226c8e: mov    rdi,r15
    0x2226c91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226c40";
}
// XP2 pending 0x2279450
GameCore::Definition::BuildingReplace::~BuildingReplace() {
    /* XP2 assembly
    0x2279450: push   rbx
    0x2279451: mov    rbx,rdi
    0x2279454: mov    rax,QWORD PTR [rip+0x18a1835]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x227945b: add    rax,0x10
    0x227945f: mov    QWORD PTR [rbx],rax
    0x2279462: lea    rdi,[rbx+0x28]
    0x2279466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227946b: lea    rdi,[rbx+0x20]
    0x227946f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279474: mov    rdi,rbx
    0x2279477: pop    rbx
    0x2279478: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279450";
}
// XP2 pending 0x2279480
GameCore::Definition::BuildingReplace::~BuildingReplace() {
    /* XP2 assembly
    0x2279480: push   rbx
    0x2279481: mov    rbx,rdi
    0x2279484: call   1f17110 <GameCore::Definition::BuildingReplace::~BuildingReplace()@plt>
    0x2279489: mov    rdi,rbx
    0x227948c: pop    rbx
    0x227948d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279480";
}
// XP2 pending 0x2285940
int32 GameCore::Definition::BuildingReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2285940: mov    eax,DWORD PTR [rdi+0x10]
    0x2285943: ret
    */
    throw "TODO: reconstruct 0x2285940";
}
// XP2 pending 0x2226ca0
void GameCore::Definition::BuildingReplace::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2226ca0: mov    DWORD PTR [rdi+0x10],esi
    0x2226ca3: ret
    */
    throw "TODO: reconstruct 0x2226ca0";
}
// XP2 pending 0x22b4850
void GameCore::Definition::BuildingReplace::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b4850: mov    DWORD PTR [rdi+0x14],esi
    0x22b4853: ret
    */
    throw "TODO: reconstruct 0x22b4850";
}
// XP2 pending 0x21ed920
void GameCore::Definition::BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    /* XP2 assembly
    0x21ed920: push   r14
    0x21ed922: push   rbx
    0x21ed923: push   rax
    0x21ed924: mov    rbx,rsi
    0x21ed927: mov    r14,rdi
    0x21ed92a: lea    rdi,[r14+0x20]
    0x21ed92e: test   rbx,rbx
    0x21ed931: je     21ed945
    0x21ed933: mov    rsi,rbx
    0x21ed936: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed93b: mov    rdi,rbx
    0x21ed93e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ed943: jmp    21ed94c
    0x21ed945: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ed94a: xor    eax,eax
    0x21ed94c: mov    DWORD PTR [r14+0x18],eax
    0x21ed950: add    rsp,0x8
    0x21ed954: pop    rbx
    0x21ed955: pop    r14
    0x21ed957: ret
    */
    throw "TODO: reconstruct 0x21ed920";
}
// XP2 pending 0x21ed960
void GameCore::Definition::BuildingReplace::SetReplacesBuildingType(const char * replacesBuildingType) {
    /* XP2 assembly
    0x21ed960: add    rdi,0x28
    0x21ed964: test   rsi,rsi
    0x21ed967: je     21ed96e
    0x21ed969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ed960";
}
// XP2 pending 0x2287540
void GameCore::Definition::BuildingReplace::SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference) {
    /* XP2 assembly
    0x2287540: mov    QWORD PTR [rdi+0x30],rsi
    0x2287544: ret
    */
    throw "TODO: reconstruct 0x2287540";
}
// XP2 pending 0x2287570
void GameCore::Definition::BuildingReplace::SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference) {
    /* XP2 assembly
    0x2287570: mov    QWORD PTR [rdi+0x38],rsi
    0x2287574: ret
    */
    throw "TODO: reconstruct 0x2287570";
}
// XP2 pending 0x231b170
void GameCore::Definition::BuildingReplace::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b170: ret
    */
    throw "TODO: reconstruct 0x231b170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder
// XP2 pending 0x2287500
const char * GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287500: lea    rax,[rip+0xbbf8d8]        # 2e46ddf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x111bf>
    0x2287507: ret
    */
    throw "TODO: reconstruct 0x2287500";
}
// XP2 pending 0x2287530
void GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference) {
    /* XP2 assembly
    0x2287530: jmp    1e479d0 <GameCore::Definition::BuildingReplace::SetBaseBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceCollectionBuilder
// XP2 pending 0x21ed980
GameCore::Definition::BuildingReplace * GameCore::Definition::BuildingReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ed980: push   r14
    0x21ed982: push   rbx
    0x21ed983: push   rax
    0x21ed984: mov    r14,rdi
    0x21ed987: mov    edi,0x40
    0x21ed98c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ed991: mov    rbx,rax
    0x21ed994: xorps  xmm0,xmm0
    0x21ed997: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ed99b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ed99f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ed9a3: movaps XMMWORD PTR [rbx],xmm0
    0x21ed9a6: mov    rdi,rbx
    0x21ed9a9: call   1e93070 <GameCore::Definition::BuildingReplace::BuildingReplace()@plt>
    0x21ed9ae: mov    rax,QWORD PTR [r14]
    0x21ed9b1: xor    esi,esi
    0x21ed9b3: mov    rdi,r14
    0x21ed9b6: call   QWORD PTR [rax+0xf8]
    0x21ed9bc: mov    rdi,rbx
    0x21ed9bf: mov    esi,eax
    0x21ed9c1: call   1e39fa0 <GameCore::Definition::BuildingReplace::SetDatabaseRowId(int)@plt>
    0x21ed9c6: mov    rax,QWORD PTR [r14]
    0x21ed9c9: mov    esi,0x1
    0x21ed9ce: mov    rdi,r14
    0x21ed9d1: call   QWORD PTR [rax+0xe8]
    0x21ed9d7: mov    rdi,rbx
    0x21ed9da: mov    rsi,rax
    0x21ed9dd: call   1efb410 <GameCore::Definition::BuildingReplace::SetCivUniqueBuildingType(char const*)@plt>
    0x21ed9e2: mov    rax,QWORD PTR [r14]
    0x21ed9e5: mov    esi,0x2
    0x21ed9ea: mov    rdi,r14
    0x21ed9ed: call   QWORD PTR [rax+0xe8]
    0x21ed9f3: mov    rdi,rbx
    0x21ed9f6: mov    rsi,rax
    0x21ed9f9: call   1f4e760 <GameCore::Definition::BuildingReplace::SetReplacesBuildingType(char const*)@plt>
    0x21ed9fe: mov    rax,rbx
    0x21eda01: add    rsp,0x8
    0x21eda05: pop    rbx
    0x21eda06: pop    r14
    0x21eda08: ret
    0x21eda09: mov    r14,rax
    0x21eda0c: mov    rdi,rbx
    0x21eda0f: call   1e79f60 <operator delete(void*)@plt>
    0x21eda14: mov    rdi,r14
    0x21eda17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ed980";
}
// XP2 pending 0x21eda20
const char * GameCore::Definition::BuildingReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eda20: lea    rax,[rip+0xc49a91]        # 2e374b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1898>
    0x21eda27: ret
    */
    throw "TODO: reconstruct 0x21eda20";
}
// XP2 pending 0x21eda30
const char * GameCore::Definition::BuildingReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eda30: lea    rax,[rip+0xc49aa7]        # 2e374de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18be>
    0x21eda37: ret
    */
    throw "TODO: reconstruct 0x21eda30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder
// XP2 pending 0x2287550
const char * GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287550: lea    rax,[rip+0xbbf92d]        # 2e46e84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11264>
    0x2287557: ret
    */
    throw "TODO: reconstruct 0x2287550";
}
// XP2 pending 0x2287560
void GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference) {
    /* XP2 assembly
    0x2287560: jmp    1f5deb0 <GameCore::Definition::BuildingReplace::SetReplacementBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287560";
}
#endif // XP2 scaffold
