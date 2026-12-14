
#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnit
// XP2 pending 0x226d6c0
GameCore::Definition::Route_ValidBuildUnit::Route_ValidBuildUnit() {
    /* XP2 assembly
    0x226d6c0: push   r15
    0x226d6c2: push   r14
    0x226d6c4: push   rbx
    0x226d6c5: mov    rbx,rdi
    0x226d6c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d6cd: mov    rax,QWORD PTR [rip+0x189d9fc]        # 3b0b0d0 <vtable for GameCore::Definition::Route_ValidBuildUnit+0xe3ca8>
    0x226d6d4: add    rax,0x10
    0x226d6d8: mov    QWORD PTR [rbx],rax
    0x226d6db: lea    r14,[rbx+0x18]
    0x226d6df: mov    rdi,r14
    0x226d6e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d6e7: lea    rdi,[rbx+0x20]
    0x226d6eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d6f0: pop    rbx
    0x226d6f1: pop    r14
    0x226d6f3: pop    r15
    0x226d6f5: ret
    0x226d6f6: mov    r15,rax
    0x226d6f9: mov    rdi,r14
    0x226d6fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d701: jmp    226d706
    0x226d703: mov    r15,rax
    0x226d706: mov    rdi,rbx
    0x226d709: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d70e: mov    rdi,r15
    0x226d711: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d6c0";
}
// XP2 pending 0x22800d0
GameCore::Definition::Route_ValidBuildUnit::~Route_ValidBuildUnit() {
    /* XP2 assembly
    0x22800d0: push   rbx
    0x22800d1: mov    rbx,rdi
    0x22800d4: mov    rax,QWORD PTR [rip+0x188aff5]        # 3b0b0d0 <vtable for GameCore::Definition::Route_ValidBuildUnit+0xe3ca8>
    0x22800db: add    rax,0x10
    0x22800df: mov    QWORD PTR [rbx],rax
    0x22800e2: lea    rdi,[rbx+0x20]
    0x22800e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800eb: lea    rdi,[rbx+0x18]
    0x22800ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800f4: mov    rdi,rbx
    0x22800f7: pop    rbx
    0x22800f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22800d0";
}
// XP2 pending 0x2280100
GameCore::Definition::Route_ValidBuildUnit::~Route_ValidBuildUnit() {
    /* XP2 assembly
    0x2280100: push   rbx
    0x2280101: mov    rbx,rdi
    0x2280104: call   1e829f0 <GameCore::Definition::Route_ValidBuildUnit::~Route_ValidBuildUnit()@plt>
    0x2280109: mov    rdi,rbx
    0x228010c: pop    rbx
    0x228010d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280100";
}
// XP2 pending 0x23206c0
int32 GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23206c0: mov    eax,DWORD PTR [rdi+0x10]
    0x23206c3: ret
    */
    throw "TODO: reconstruct 0x23206c0";
}
// XP2 pending 0x226d720
void GameCore::Definition::Route_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226d720: mov    DWORD PTR [rdi+0x10],esi
    0x226d723: ret
    */
    throw "TODO: reconstruct 0x226d720";
}
// XP2 pending 0x2301580
void GameCore::Definition::Route_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2301580: mov    DWORD PTR [rdi+0x14],esi
    0x2301583: ret
    */
    throw "TODO: reconstruct 0x2301580";
}
// XP2 pending 0x2216c00
void GameCore::Definition::Route_ValidBuildUnit::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216c00: add    rdi,0x18
    0x2216c04: test   rsi,rsi
    0x2216c07: je     2216c0e
    0x2216c09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216c0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216c00";
}
// XP2 pending 0x2216c20
void GameCore::Definition::Route_ValidBuildUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x2216c20: add    rdi,0x20
    0x2216c24: test   rsi,rsi
    0x2216c27: je     2216c2e
    0x2216c29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216c2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216c20";
}
// XP2 pending 0x2320a80
void GameCore::Definition::Route_ValidBuildUnit::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a80: mov    QWORD PTR [rdi+0x28],rsi
    0x2320a84: ret
    */
    throw "TODO: reconstruct 0x2320a80";
}
// XP2 pending 0x2320ab0
void GameCore::Definition::Route_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2320ab0: mov    QWORD PTR [rdi+0x30],rsi
    0x2320ab4: ret
    */
    throw "TODO: reconstruct 0x2320ab0";
}
// XP2 pending 0x231e130
void GameCore::Definition::Route_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e130: ret
    */
    throw "TODO: reconstruct 0x231e130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitCollectionBuilder
// XP2 pending 0x2216c40
GameCore::Definition::Route_ValidBuildUnit * GameCore::Definition::Route_ValidBuildUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216c40: push   r14
    0x2216c42: push   rbx
    0x2216c43: push   rax
    0x2216c44: mov    r14,rdi
    0x2216c47: mov    edi,0x38
    0x2216c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216c51: mov    rbx,rax
    0x2216c54: xorps  xmm0,xmm0
    0x2216c57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2216c5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216c5f: movaps XMMWORD PTR [rbx],xmm0
    0x2216c62: mov    QWORD PTR [rbx+0x30],0x0
    0x2216c6a: mov    rdi,rbx
    0x2216c6d: call   1f75b30 <GameCore::Definition::Route_ValidBuildUnit::Route_ValidBuildUnit()@plt>
    0x2216c72: mov    rax,QWORD PTR [r14]
    0x2216c75: xor    esi,esi
    0x2216c77: mov    rdi,r14
    0x2216c7a: call   QWORD PTR [rax+0xf8]
    0x2216c80: mov    rdi,rbx
    0x2216c83: mov    esi,eax
    0x2216c85: call   1e3ad50 <GameCore::Definition::Route_ValidBuildUnit::SetDatabaseRowId(int)@plt>
    0x2216c8a: mov    rax,QWORD PTR [r14]
    0x2216c8d: mov    esi,0x1
    0x2216c92: mov    rdi,r14
    0x2216c95: call   QWORD PTR [rax+0xe8]
    0x2216c9b: mov    rdi,rbx
    0x2216c9e: mov    rsi,rax
    0x2216ca1: call   1e9ac20 <GameCore::Definition::Route_ValidBuildUnit::SetRouteType(char const*)@plt>
    0x2216ca6: mov    rax,QWORD PTR [r14]
    0x2216ca9: mov    esi,0x2
    0x2216cae: mov    rdi,r14
    0x2216cb1: call   QWORD PTR [rax+0xe8]
    0x2216cb7: mov    rdi,rbx
    0x2216cba: mov    rsi,rax
    0x2216cbd: call   1e9abd0 <GameCore::Definition::Route_ValidBuildUnit::SetUnitType(char const*)@plt>
    0x2216cc2: mov    rax,rbx
    0x2216cc5: add    rsp,0x8
    0x2216cc9: pop    rbx
    0x2216cca: pop    r14
    0x2216ccc: ret
    0x2216ccd: mov    r14,rax
    0x2216cd0: mov    rdi,rbx
    0x2216cd3: call   1e79f60 <operator delete(void*)@plt>
    0x2216cd8: mov    rdi,r14
    0x2216cdb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216c40";
}
// XP2 pending 0x2216ce0
const char * GameCore::Definition::Route_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216ce0: lea    rax,[rip+0xc2a3d2]        # 2e410b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb499>
    0x2216ce7: ret
    */
    throw "TODO: reconstruct 0x2216ce0";
}
// XP2 pending 0x2216cf0
const char * GameCore::Definition::Route_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216cf0: lea    rax,[rip+0xc2a3ed]        # 2e410e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb4c4>
    0x2216cf7: ret
    */
    throw "TODO: reconstruct 0x2216cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder
// XP2 pending 0x2320a60
const char * GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320a60: lea    rax,[rip+0xb34523]        # 2e54f8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f36a>
    0x2320a67: ret
    */
    throw "TODO: reconstruct 0x2320a60";
}
// XP2 pending 0x2320a70
void GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a70: jmp    1e99d20 <GameCore::Definition::Route_ValidBuildUnit::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    throw "TODO: reconstruct 0x2320a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder
// XP2 pending 0x2320a90
const char * GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320a90: lea    rax,[rip+0xb3458c]        # 2e55023 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f403>
    0x2320a97: ret
    */
    throw "TODO: reconstruct 0x2320a90";
}
// XP2 pending 0x2320aa0
void GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2320aa0: jmp    1e25b20 <GameCore::Definition::Route_ValidBuildUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2320aa0";
}
#endif // XP2 scaffold
