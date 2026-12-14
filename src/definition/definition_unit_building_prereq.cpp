
#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereq
// XP2 pending 0x2276fb0
GameCore::Definition::Unit_BuildingPrereq::Unit_BuildingPrereq() {
    /* XP2 assembly
    0x2276fb0: push   r15
    0x2276fb2: push   r14
    0x2276fb4: push   rbx
    0x2276fb5: mov    rbx,rdi
    0x2276fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276fbd: mov    rax,QWORD PTR [rip+0x188fc74]        # 3b06c38 <vtable for GameCore::Definition::Unit_BuildingPrereq+0xdea90>
    0x2276fc4: add    rax,0x10
    0x2276fc8: mov    QWORD PTR [rbx],rax
    0x2276fcb: lea    r14,[rbx+0x20]
    0x2276fcf: mov    rdi,r14
    0x2276fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276fd7: lea    rdi,[rbx+0x28]
    0x2276fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276fe0: pop    rbx
    0x2276fe1: pop    r14
    0x2276fe3: pop    r15
    0x2276fe5: ret
    0x2276fe6: mov    r15,rax
    0x2276fe9: mov    rdi,r14
    0x2276fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276ff1: jmp    2276ff6
    0x2276ff3: mov    r15,rax
    0x2276ff6: mov    rdi,rbx
    0x2276ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276ffe: mov    rdi,r15
    0x2277001: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276fb0";
}
// XP2 pending 0x2281a90
GameCore::Definition::Unit_BuildingPrereq::~Unit_BuildingPrereq() {
    /* XP2 assembly
    0x2281a90: push   rbx
    0x2281a91: mov    rbx,rdi
    0x2281a94: mov    rax,QWORD PTR [rip+0x188519d]        # 3b06c38 <vtable for GameCore::Definition::Unit_BuildingPrereq+0xdea90>
    0x2281a9b: add    rax,0x10
    0x2281a9f: mov    QWORD PTR [rbx],rax
    0x2281aa2: lea    rdi,[rbx+0x28]
    0x2281aa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281aab: lea    rdi,[rbx+0x20]
    0x2281aaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ab4: mov    rdi,rbx
    0x2281ab7: pop    rbx
    0x2281ab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281a90";
}
// XP2 pending 0x2281ac0
GameCore::Definition::Unit_BuildingPrereq::~Unit_BuildingPrereq() {
    /* XP2 assembly
    0x2281ac0: push   rbx
    0x2281ac1: mov    rbx,rdi
    0x2281ac4: call   1fa2f40 <GameCore::Definition::Unit_BuildingPrereq::~Unit_BuildingPrereq()@plt>
    0x2281ac9: mov    rdi,rbx
    0x2281acc: pop    rbx
    0x2281acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281ac0";
}
// XP2 pending 0x2325770
int32 GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2325770: mov    eax,DWORD PTR [rdi+0x10]
    0x2325773: ret
    */
    throw "TODO: reconstruct 0x2325770";
}
// XP2 pending 0x2277010
void GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277010: mov    DWORD PTR [rdi+0x10],esi
    0x2277013: ret
    */
    throw "TODO: reconstruct 0x2277010";
}
// XP2 pending 0x230fed0
void GameCore::Definition::Unit_BuildingPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230fed0: mov    DWORD PTR [rdi+0x14],esi
    0x230fed3: ret
    */
    throw "TODO: reconstruct 0x230fed0";
}
// XP2 pending 0x2277020
void GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int32 numSupported) {
    /* XP2 assembly
    0x2277020: mov    DWORD PTR [rdi+0x18],esi
    0x2277023: ret
    */
    throw "TODO: reconstruct 0x2277020";
}
// XP2 pending 0x221e370
void GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    /* XP2 assembly
    0x221e370: add    rdi,0x20
    0x221e374: test   rsi,rsi
    0x221e377: je     221e37e
    0x221e379: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e37e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e370";
}
// XP2 pending 0x221e390
void GameCore::Definition::Unit_BuildingPrereq::SetUnit(const char * unit) {
    /* XP2 assembly
    0x221e390: add    rdi,0x28
    0x221e394: test   rsi,rsi
    0x221e397: je     221e39e
    0x221e399: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e39e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e390";
}
// XP2 pending 0x2325790
void GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x2325790: mov    QWORD PTR [rdi+0x30],rsi
    0x2325794: ret
    */
    throw "TODO: reconstruct 0x2325790";
}
// XP2 pending 0x23257c0
void GameCore::Definition::Unit_BuildingPrereq::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x23257c0: mov    QWORD PTR [rdi+0x38],rsi
    0x23257c4: ret
    */
    throw "TODO: reconstruct 0x23257c0";
}
// XP2 pending 0x231ecf0
void GameCore::Definition::Unit_BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ecf0: ret
    */
    throw "TODO: reconstruct 0x231ecf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqCollectionBuilder
// XP2 pending 0x221e3b0
GameCore::Definition::Unit_BuildingPrereq * GameCore::Definition::Unit_BuildingPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e3b0: push   r14
    0x221e3b2: push   rbx
    0x221e3b3: push   rax
    0x221e3b4: mov    r14,rdi
    0x221e3b7: mov    edi,0x40
    0x221e3bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e3c1: mov    rbx,rax
    0x221e3c4: xorps  xmm0,xmm0
    0x221e3c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e3cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e3cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e3d3: movaps XMMWORD PTR [rbx],xmm0
    0x221e3d6: mov    rdi,rbx
    0x221e3d9: call   1e0be70 <GameCore::Definition::Unit_BuildingPrereq::Unit_BuildingPrereq()@plt>
    0x221e3de: mov    rax,QWORD PTR [r14]
    0x221e3e1: xor    esi,esi
    0x221e3e3: mov    rdi,r14
    0x221e3e6: call   QWORD PTR [rax+0xf8]
    0x221e3ec: mov    rdi,rbx
    0x221e3ef: mov    esi,eax
    0x221e3f1: call   1e07890 <GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int)@plt>
    0x221e3f6: mov    rax,QWORD PTR [r14]
    0x221e3f9: mov    esi,0x1
    0x221e3fe: mov    rdi,r14
    0x221e401: call   QWORD PTR [rax+0xf8]
    0x221e407: mov    rdi,rbx
    0x221e40a: mov    esi,eax
    0x221e40c: call   1fac950 <GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int)@plt>
    0x221e411: mov    rax,QWORD PTR [r14]
    0x221e414: mov    esi,0x2
    0x221e419: mov    rdi,r14
    0x221e41c: call   QWORD PTR [rax+0xe8]
    0x221e422: mov    rdi,rbx
    0x221e425: mov    rsi,rax
    0x221e428: call   1f6e170 <GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuilding(char const*)@plt>
    0x221e42d: mov    rax,QWORD PTR [r14]
    0x221e430: mov    esi,0x3
    0x221e435: mov    rdi,r14
    0x221e438: call   QWORD PTR [rax+0xe8]
    0x221e43e: mov    rdi,rbx
    0x221e441: mov    rsi,rax
    0x221e444: call   1e6a870 <GameCore::Definition::Unit_BuildingPrereq::SetUnit(char const*)@plt>
    0x221e449: mov    rax,rbx
    0x221e44c: add    rsp,0x8
    0x221e450: pop    rbx
    0x221e451: pop    r14
    0x221e453: ret
    0x221e454: mov    r14,rax
    0x221e457: mov    rdi,rbx
    0x221e45a: call   1e79f60 <operator delete(void*)@plt>
    0x221e45f: mov    rdi,r14
    0x221e462: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e3b0";
}
// XP2 pending 0x221e470
const char * GameCore::Definition::Unit_BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e470: lea    rax,[rip+0xc24fcc]        # 2e43443 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd823>
    0x221e477: ret
    */
    throw "TODO: reconstruct 0x221e470";
}
// XP2 pending 0x221e480
const char * GameCore::Definition::Unit_BuildingPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e480: lea    rax,[rip+0xc24fe6]        # 2e4346d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd84d>
    0x221e487: ret
    */
    throw "TODO: reconstruct 0x221e480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder
// XP2 pending 0x2325760
const char * GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325760: lea    rax,[rip+0xb3351e]        # 2e58c85 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23065>
    0x2325767: ret
    */
    throw "TODO: reconstruct 0x2325760";
}
// XP2 pending 0x2325780
void GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x2325780: jmp    1f91290 <GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2325780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder
// XP2 pending 0x23257a0
const char * GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23257a0: lea    rax,[rip+0xb33581]        # 2e58d28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23108>
    0x23257a7: ret
    */
    throw "TODO: reconstruct 0x23257a0";
}
// XP2 pending 0x23257b0
void GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x23257b0: jmp    1e3d8d0 <GameCore::Definition::Unit_BuildingPrereq::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x23257b0";
}
#endif // XP2 scaffold
