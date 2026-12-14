
#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCost
// XP2 pending 0x2242fe0
GameCore::Definition::Project_BuildingCost::Project_BuildingCost() {
    /* XP2 assembly
    0x2242fe0: push   r15
    0x2242fe2: push   r14
    0x2242fe4: push   rbx
    0x2242fe5: mov    rbx,rdi
    0x2242fe8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2242fed: mov    rax,QWORD PTR [rip+0x18d9764]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x2242ff4: add    rax,0x10
    0x2242ff8: mov    QWORD PTR [rbx],rax
    0x2242ffb: lea    r14,[rbx+0x20]
    0x2242fff: mov    rdi,r14
    0x2243002: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243007: lea    rdi,[rbx+0x28]
    0x224300b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243010: pop    rbx
    0x2243011: pop    r14
    0x2243013: pop    r15
    0x2243015: ret
    0x2243016: mov    r15,rax
    0x2243019: mov    rdi,r14
    0x224301c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243021: jmp    2243026
    0x2243023: mov    r15,rax
    0x2243026: mov    rdi,rbx
    0x2243029: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224302e: mov    rdi,r15
    0x2243031: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242fe0";
}
// XP2 pending 0x227eca0
GameCore::Definition::Project_BuildingCost::~Project_BuildingCost() {
    /* XP2 assembly
    0x227eca0: push   rbx
    0x227eca1: mov    rbx,rdi
    0x227eca4: mov    rax,QWORD PTR [rip+0x189daad]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x227ecab: add    rax,0x10
    0x227ecaf: mov    QWORD PTR [rbx],rax
    0x227ecb2: lea    rdi,[rbx+0x28]
    0x227ecb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecbb: lea    rdi,[rbx+0x20]
    0x227ecbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecc4: mov    rdi,rbx
    0x227ecc7: pop    rbx
    0x227ecc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227eca0";
}
// XP2 pending 0x227ecd0
GameCore::Definition::Project_BuildingCost::~Project_BuildingCost() {
    /* XP2 assembly
    0x227ecd0: push   rbx
    0x227ecd1: mov    rbx,rdi
    0x227ecd4: call   1f7bf10 <GameCore::Definition::Project_BuildingCost::~Project_BuildingCost()@plt>
    0x227ecd9: mov    rdi,rbx
    0x227ecdc: pop    rbx
    0x227ecdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ecd0";
}
// XP2 pending 0x229b880
int32 GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b880: mov    eax,DWORD PTR [rdi+0x10]
    0x229b883: ret
    */
    throw "TODO: reconstruct 0x229b880";
}
// XP2 pending 0x2243040
void GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2243040: mov    DWORD PTR [rdi+0x10],esi
    0x2243043: ret
    */
    throw "TODO: reconstruct 0x2243040";
}
// XP2 pending 0x22f1940
void GameCore::Definition::Project_BuildingCost::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f1940: mov    DWORD PTR [rdi+0x14],esi
    0x22f1943: ret
    */
    throw "TODO: reconstruct 0x22f1940";
}
// XP2 pending 0x2206840
void GameCore::Definition::Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    /* XP2 assembly
    0x2206840: push   r14
    0x2206842: push   rbx
    0x2206843: push   rax
    0x2206844: mov    rbx,rsi
    0x2206847: mov    r14,rdi
    0x220684a: lea    rdi,[r14+0x20]
    0x220684e: test   rbx,rbx
    0x2206851: je     2206865
    0x2206853: mov    rsi,rbx
    0x2206856: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220685b: mov    rdi,rbx
    0x220685e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206863: jmp    220686c
    0x2206865: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220686a: xor    eax,eax
    0x220686c: mov    DWORD PTR [r14+0x18],eax
    0x2206870: add    rsp,0x8
    0x2206874: pop    rbx
    0x2206875: pop    r14
    0x2206877: ret
    */
    throw "TODO: reconstruct 0x2206840";
}
// XP2 pending 0x2206880
void GameCore::Definition::Project_BuildingCost::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206880: push   r14
    0x2206882: push   rbx
    0x2206883: push   rax
    0x2206884: mov    rbx,rsi
    0x2206887: mov    r14,rdi
    0x220688a: lea    rdi,[r14+0x28]
    0x220688e: test   rbx,rbx
    0x2206891: je     22068a5
    0x2206893: mov    rsi,rbx
    0x2206896: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220689b: mov    rdi,rbx
    0x220689e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22068a3: jmp    22068ac
    0x22068a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22068aa: xor    eax,eax
    0x22068ac: mov    DWORD PTR [r14+0x1c],eax
    0x22068b0: add    rsp,0x8
    0x22068b4: pop    rbx
    0x22068b5: pop    r14
    0x22068b7: ret
    */
    throw "TODO: reconstruct 0x2206880";
}
// XP2 pending 0x229b8a0
void GameCore::Definition::Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) {
    /* XP2 assembly
    0x229b8a0: mov    QWORD PTR [rdi+0x30],rsi
    0x229b8a4: ret
    */
    throw "TODO: reconstruct 0x229b8a0";
}
// XP2 pending 0x229b8d0
void GameCore::Definition::Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b8d0: mov    QWORD PTR [rdi+0x38],rsi
    0x229b8d4: ret
    */
    throw "TODO: reconstruct 0x229b8d0";
}
// XP2 pending 0x231d590
void GameCore::Definition::Project_BuildingCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d590: ret
    */
    throw "TODO: reconstruct 0x231d590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostCollectionBuilder
// XP2 pending 0x22068c0
GameCore::Definition::Project_BuildingCost * GameCore::Definition::Project_BuildingCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22068c0: push   r14
    0x22068c2: push   rbx
    0x22068c3: push   rax
    0x22068c4: mov    r14,rdi
    0x22068c7: mov    edi,0x40
    0x22068cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22068d1: mov    rbx,rax
    0x22068d4: xorps  xmm0,xmm0
    0x22068d7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22068db: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22068df: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22068e3: movaps XMMWORD PTR [rbx],xmm0
    0x22068e6: mov    rdi,rbx
    0x22068e9: call   1edeff0 <GameCore::Definition::Project_BuildingCost::Project_BuildingCost()@plt>
    0x22068ee: mov    rax,QWORD PTR [r14]
    0x22068f1: xor    esi,esi
    0x22068f3: mov    rdi,r14
    0x22068f6: call   QWORD PTR [rax+0xf8]
    0x22068fc: mov    rdi,rbx
    0x22068ff: mov    esi,eax
    0x2206901: call   1f00510 <GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int)@plt>
    0x2206906: mov    rax,QWORD PTR [r14]
    0x2206909: mov    esi,0x1
    0x220690e: mov    rdi,r14
    0x2206911: call   QWORD PTR [rax+0xe8]
    0x2206917: mov    rdi,rbx
    0x220691a: mov    rsi,rax
    0x220691d: call   1e977a0 <GameCore::Definition::Project_BuildingCost::SetConsumedBuildingType(char const*)@plt>
    0x2206922: mov    rax,QWORD PTR [r14]
    0x2206925: mov    esi,0x2
    0x220692a: mov    rdi,r14
    0x220692d: call   QWORD PTR [rax+0xe8]
    0x2206933: mov    rdi,rbx
    0x2206936: mov    rsi,rax
    0x2206939: call   1eba830 <GameCore::Definition::Project_BuildingCost::SetProjectType(char const*)@plt>
    0x220693e: mov    rax,rbx
    0x2206941: add    rsp,0x8
    0x2206945: pop    rbx
    0x2206946: pop    r14
    0x2206948: ret
    0x2206949: mov    r14,rax
    0x220694c: mov    rdi,rbx
    0x220694f: call   1e79f60 <operator delete(void*)@plt>
    0x2206954: mov    rdi,r14
    0x2206957: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22068c0";
}
// XP2 pending 0x2206960
const char * GameCore::Definition::Project_BuildingCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206960: lea    rax,[rip+0xc389b0]        # 2e3f317 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x96f7>
    0x2206967: ret
    */
    throw "TODO: reconstruct 0x2206960";
}
// XP2 pending 0x2206970
const char * GameCore::Definition::Project_BuildingCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206970: lea    rax,[rip+0xc389cb]        # 2e3f342 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9722>
    0x2206977: ret
    */
    throw "TODO: reconstruct 0x2206970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder
// XP2 pending 0x229b850
const char * GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b850: lea    rax,[rip+0xbb74d7]        # 2e52d2e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d10e>
    0x229b857: ret
    */
    throw "TODO: reconstruct 0x229b850";
}
// XP2 pending 0x229b890
void GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference) {
    /* XP2 assembly
    0x229b890: jmp    1f7a570 <GameCore::Definition::Project_BuildingCost::SetConsumedBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x229b890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder
// XP2 pending 0x229b8b0
const char * GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b8b0: lea    rax,[rip+0xbb7521]        # 2e52dd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d1b8>
    0x229b8b7: ret
    */
    throw "TODO: reconstruct 0x229b8b0";
}
// XP2 pending 0x229b8c0
void GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b8c0: jmp    1e7e980 <GameCore::Definition::Project_BuildingCost::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229b8c0";
}
#endif // XP2 scaffold
