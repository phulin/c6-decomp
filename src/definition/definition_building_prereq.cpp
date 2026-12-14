
#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereq
// XP2 pending 0x22269d0
GameCore::Definition::BuildingPrereq::BuildingPrereq() {
    /* XP2 assembly
    0x22269d0: push   r15
    0x22269d2: push   r14
    0x22269d4: push   rbx
    0x22269d5: mov    rbx,rdi
    0x22269d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22269dd: mov    rax,QWORD PTR [rip+0x18ebae4]        # 3b124c8 <vtable for GameCore::Definition::BuildingPrereq+0xee920>
    0x22269e4: add    rax,0x10
    0x22269e8: mov    QWORD PTR [rbx],rax
    0x22269eb: lea    r14,[rbx+0x18]
    0x22269ef: mov    rdi,r14
    0x22269f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22269f7: lea    rdi,[rbx+0x20]
    0x22269fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226a00: pop    rbx
    0x2226a01: pop    r14
    0x2226a03: pop    r15
    0x2226a05: ret
    0x2226a06: mov    r15,rax
    0x2226a09: mov    rdi,r14
    0x2226a0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226a11: jmp    2226a16
    0x2226a13: mov    r15,rax
    0x2226a16: mov    rdi,rbx
    0x2226a19: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226a1e: mov    rdi,r15
    0x2226a21: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22269d0";
}
// XP2 pending 0x2279400
GameCore::Definition::BuildingPrereq::~BuildingPrereq() {
    /* XP2 assembly
    0x2279400: push   rbx
    0x2279401: mov    rbx,rdi
    0x2279404: mov    rax,QWORD PTR [rip+0x18990bd]        # 3b124c8 <vtable for GameCore::Definition::BuildingPrereq+0xee920>
    0x227940b: add    rax,0x10
    0x227940f: mov    QWORD PTR [rbx],rax
    0x2279412: lea    rdi,[rbx+0x20]
    0x2279416: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227941b: lea    rdi,[rbx+0x18]
    0x227941f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279424: mov    rdi,rbx
    0x2279427: pop    rbx
    0x2279428: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279400";
}
// XP2 pending 0x2279430
GameCore::Definition::BuildingPrereq::~BuildingPrereq() {
    /* XP2 assembly
    0x2279430: push   rbx
    0x2279431: mov    rbx,rdi
    0x2279434: call   1f73630 <GameCore::Definition::BuildingPrereq::~BuildingPrereq()@plt>
    0x2279439: mov    rdi,rbx
    0x227943c: pop    rbx
    0x227943d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279430";
}
// XP2 pending 0x22874a0
int32 GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22874a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22874a3: ret
    */
    throw "TODO: reconstruct 0x22874a0";
}
// XP2 pending 0x2226a30
void GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2226a30: mov    DWORD PTR [rdi+0x10],esi
    0x2226a33: ret
    */
    throw "TODO: reconstruct 0x2226a30";
}
// XP2 pending 0x22b4550
void GameCore::Definition::BuildingPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b4550: mov    DWORD PTR [rdi+0x14],esi
    0x22b4553: ret
    */
    throw "TODO: reconstruct 0x22b4550";
}
// XP2 pending 0x21ed800
void GameCore::Definition::BuildingPrereq::SetBuilding(const char * building) {
    /* XP2 assembly
    0x21ed800: add    rdi,0x18
    0x21ed804: test   rsi,rsi
    0x21ed807: je     21ed80e
    0x21ed809: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed80e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ed800";
}
// XP2 pending 0x21ed820
void GameCore::Definition::BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    /* XP2 assembly
    0x21ed820: add    rdi,0x20
    0x21ed824: test   rsi,rsi
    0x21ed827: je     21ed82e
    0x21ed829: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed82e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ed820";
}
// XP2 pending 0x22874c0
void GameCore::Definition::BuildingPrereq::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x22874c0: mov    QWORD PTR [rdi+0x28],rsi
    0x22874c4: ret
    */
    throw "TODO: reconstruct 0x22874c0";
}
// XP2 pending 0x22874f0
void GameCore::Definition::BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x22874f0: mov    QWORD PTR [rdi+0x30],rsi
    0x22874f4: ret
    */
    throw "TODO: reconstruct 0x22874f0";
}
// XP2 pending 0x231b160
void GameCore::Definition::BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b160: ret
    */
    throw "TODO: reconstruct 0x231b160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder
// XP2 pending 0x2287470
const char * GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287470: lea    rax,[rip+0xbbf832]        # 2e46ca9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11089>
    0x2287477: ret
    */
    throw "TODO: reconstruct 0x2287470";
}
// XP2 pending 0x22874b0
void GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x22874b0: jmp    1e3f5a0 <GameCore::Definition::BuildingPrereq::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x22874b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqCollectionBuilder
// XP2 pending 0x21ed840
GameCore::Definition::BuildingPrereq * GameCore::Definition::BuildingPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ed840: push   r14
    0x21ed842: push   rbx
    0x21ed843: push   rax
    0x21ed844: mov    r14,rdi
    0x21ed847: mov    edi,0x38
    0x21ed84c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ed851: mov    rbx,rax
    0x21ed854: xorps  xmm0,xmm0
    0x21ed857: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ed85b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ed85f: movaps XMMWORD PTR [rbx],xmm0
    0x21ed862: mov    QWORD PTR [rbx+0x30],0x0
    0x21ed86a: mov    rdi,rbx
    0x21ed86d: call   1f35e70 <GameCore::Definition::BuildingPrereq::BuildingPrereq()@plt>
    0x21ed872: mov    rax,QWORD PTR [r14]
    0x21ed875: xor    esi,esi
    0x21ed877: mov    rdi,r14
    0x21ed87a: call   QWORD PTR [rax+0xf8]
    0x21ed880: mov    rdi,rbx
    0x21ed883: mov    esi,eax
    0x21ed885: call   1e44fc0 <GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int)@plt>
    0x21ed88a: mov    rax,QWORD PTR [r14]
    0x21ed88d: mov    esi,0x1
    0x21ed892: mov    rdi,r14
    0x21ed895: call   QWORD PTR [rax+0xe8]
    0x21ed89b: mov    rdi,rbx
    0x21ed89e: mov    rsi,rax
    0x21ed8a1: call   1f61b30 <GameCore::Definition::BuildingPrereq::SetBuilding(char const*)@plt>
    0x21ed8a6: mov    rax,QWORD PTR [r14]
    0x21ed8a9: mov    esi,0x2
    0x21ed8ae: mov    rdi,r14
    0x21ed8b1: call   QWORD PTR [rax+0xe8]
    0x21ed8b7: mov    rdi,rbx
    0x21ed8ba: mov    rsi,rax
    0x21ed8bd: call   1e7a300 <GameCore::Definition::BuildingPrereq::SetPrereqBuilding(char const*)@plt>
    0x21ed8c2: mov    rax,rbx
    0x21ed8c5: add    rsp,0x8
    0x21ed8c9: pop    rbx
    0x21ed8ca: pop    r14
    0x21ed8cc: ret
    0x21ed8cd: mov    r14,rax
    0x21ed8d0: mov    rdi,rbx
    0x21ed8d3: call   1e79f60 <operator delete(void*)@plt>
    0x21ed8d8: mov    rdi,r14
    0x21ed8db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ed840";
}
// XP2 pending 0x21ed8e0
const char * GameCore::Definition::BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ed8e0: lea    rax,[rip+0xc49b61]        # 2e37448 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1828>
    0x21ed8e7: ret
    */
    throw "TODO: reconstruct 0x21ed8e0";
}
// XP2 pending 0x21ed8f0
const char * GameCore::Definition::BuildingPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ed8f0: lea    rax,[rip+0xc49b76]        # 2e3746d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x184d>
    0x21ed8f7: ret
    */
    throw "TODO: reconstruct 0x21ed8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder
// XP2 pending 0x22874d0
const char * GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22874d0: lea    rax,[rip+0xbbf86a]        # 2e46d41 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11121>
    0x22874d7: ret
    */
    throw "TODO: reconstruct 0x22874d0";
}
// XP2 pending 0x22874e0
void GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x22874e0: jmp    1f52ba0 <GameCore::Definition::BuildingPrereq::SetPrereqBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x22874e0";
}
#endif // XP2 scaffold
