
#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplace
// XP2 pending 0x2276a30
GameCore::Definition::UnitReplace::UnitReplace() {
    /* XP2 assembly
    0x2276a30: push   r15
    0x2276a32: push   r14
    0x2276a34: push   rbx
    0x2276a35: mov    rbx,rdi
    0x2276a38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276a3d: mov    rax,QWORD PTR [rip+0x189051c]        # 3b06f60 <vtable for GameCore::Definition::UnitReplace+0xdee78>
    0x2276a44: add    rax,0x10
    0x2276a48: mov    QWORD PTR [rbx],rax
    0x2276a4b: lea    r14,[rbx+0x20]
    0x2276a4f: mov    rdi,r14
    0x2276a52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276a57: lea    rdi,[rbx+0x28]
    0x2276a5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276a60: pop    rbx
    0x2276a61: pop    r14
    0x2276a63: pop    r15
    0x2276a65: ret
    0x2276a66: mov    r15,rax
    0x2276a69: mov    rdi,r14
    0x2276a6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276a71: jmp    2276a76
    0x2276a73: mov    r15,rax
    0x2276a76: mov    rdi,rbx
    0x2276a79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276a7e: mov    rdi,r15
    0x2276a81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276a30";
}
// XP2 pending 0x2281990
GameCore::Definition::UnitReplace::~UnitReplace() {
    /* XP2 assembly
    0x2281990: push   rbx
    0x2281991: mov    rbx,rdi
    0x2281994: mov    rax,QWORD PTR [rip+0x18855c5]        # 3b06f60 <vtable for GameCore::Definition::UnitReplace+0xdee78>
    0x228199b: add    rax,0x10
    0x228199f: mov    QWORD PTR [rbx],rax
    0x22819a2: lea    rdi,[rbx+0x28]
    0x22819a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22819ab: lea    rdi,[rbx+0x20]
    0x22819af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22819b4: mov    rdi,rbx
    0x22819b7: pop    rbx
    0x22819b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281990";
}
// XP2 pending 0x22819c0
GameCore::Definition::UnitReplace::~UnitReplace() {
    /* XP2 assembly
    0x22819c0: push   rbx
    0x22819c1: mov    rbx,rdi
    0x22819c4: call   1f277b0 <GameCore::Definition::UnitReplace::~UnitReplace()@plt>
    0x22819c9: mov    rdi,rbx
    0x22819cc: pop    rbx
    0x22819cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22819c0";
}
// XP2 pending 0x23245c0
int32 GameCore::Definition::UnitReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23245c0: mov    eax,DWORD PTR [rdi+0x10]
    0x23245c3: ret
    */
    throw "TODO: reconstruct 0x23245c0";
}
// XP2 pending 0x2276a90
void GameCore::Definition::UnitReplace::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276a90: mov    DWORD PTR [rdi+0x10],esi
    0x2276a93: ret
    */
    throw "TODO: reconstruct 0x2276a90";
}
// XP2 pending 0x2316250
void GameCore::Definition::UnitReplace::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2316250: mov    DWORD PTR [rdi+0x14],esi
    0x2316253: ret
    */
    throw "TODO: reconstruct 0x2316250";
}
// XP2 pending 0x2316780
uint32 GameCore::Definition::UnitReplace::GetTypeHash() const {
    /* XP2 assembly
    0x2316780: mov    eax,DWORD PTR [rdi+0x18]
    0x2316783: ret
    */
    throw "TODO: reconstruct 0x2316780";
}
// XP2 pending 0x231f1d0
const char * GameCore::Definition::UnitReplace::GetTypeName() const {
    /* XP2 assembly
    0x231f1d0: add    rdi,0x20
    0x231f1d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f1d0";
}
// XP2 pending 0x221de70
void GameCore::Definition::UnitReplace::SetCivUniqueUnitType(const char * civUniqueUnitType) {
    /* XP2 assembly
    0x221de70: push   r14
    0x221de72: push   rbx
    0x221de73: push   rax
    0x221de74: mov    rbx,rsi
    0x221de77: mov    r14,rdi
    0x221de7a: lea    rdi,[r14+0x20]
    0x221de7e: test   rbx,rbx
    0x221de81: je     221de95
    0x221de83: mov    rsi,rbx
    0x221de86: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221de8b: mov    rdi,rbx
    0x221de8e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221de93: jmp    221de9c
    0x221de95: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221de9a: xor    eax,eax
    0x221de9c: mov    DWORD PTR [r14+0x18],eax
    0x221dea0: add    rsp,0x8
    0x221dea4: pop    rbx
    0x221dea5: pop    r14
    0x221dea7: ret
    */
    throw "TODO: reconstruct 0x221de70";
}
// XP2 pending 0x221deb0
void GameCore::Definition::UnitReplace::SetReplacesUnitType(const char * replacesUnitType) {
    /* XP2 assembly
    0x221deb0: add    rdi,0x28
    0x221deb4: test   rsi,rsi
    0x221deb7: je     221debe
    0x221deb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221debe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221deb0";
}
// XP2 pending 0x23256c0
void GameCore::Definition::UnitReplace::SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference) {
    /* XP2 assembly
    0x23256c0: mov    QWORD PTR [rdi+0x30],rsi
    0x23256c4: ret
    */
    throw "TODO: reconstruct 0x23256c0";
}
// XP2 pending 0x23256f0
void GameCore::Definition::UnitReplace::SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference) {
    /* XP2 assembly
    0x23256f0: mov    QWORD PTR [rdi+0x38],rsi
    0x23256f4: ret
    */
    throw "TODO: reconstruct 0x23256f0";
}
// XP2 pending 0x231f1a0
void GameCore::Definition::UnitReplace::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f1a0: push   r14
    0x231f1a2: push   rbx
    0x231f1a3: push   rax
    0x231f1a4: mov    r14,rsi
    0x231f1a7: mov    rbx,rdi
    0x231f1aa: call   1ee2630 <GameCore::Definition::UnitReplace::GetTypeName() const@plt>
    0x231f1af: mov    rdi,rbx
    0x231f1b2: mov    rsi,r14
    0x231f1b5: mov    rdx,rax
    0x231f1b8: add    rsp,0x8
    0x231f1bc: pop    rbx
    0x231f1bd: pop    r14
    0x231f1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder
// XP2 pending 0x23256a0
const char * GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23256a0: lea    rax,[rip+0xb3339a]        # 2e58a41 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22e21>
    0x23256a7: ret
    */
    throw "TODO: reconstruct 0x23256a0";
}
// XP2 pending 0x23256b0
void GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference) {
    /* XP2 assembly
    0x23256b0: jmp    1ea2b30 <GameCore::Definition::UnitReplace::SetBaseUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x23256b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceCollectionBuilder
// XP2 pending 0x221ded0
GameCore::Definition::UnitReplace * GameCore::Definition::UnitReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ded0: push   r14
    0x221ded2: push   rbx
    0x221ded3: push   rax
    0x221ded4: mov    r14,rdi
    0x221ded7: mov    edi,0x40
    0x221dedc: call   1e72570 <operator new(unsigned long)@plt>
    0x221dee1: mov    rbx,rax
    0x221dee4: xorps  xmm0,xmm0
    0x221dee7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221deeb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221deef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221def3: movaps XMMWORD PTR [rbx],xmm0
    0x221def6: mov    rdi,rbx
    0x221def9: call   1ec6fe0 <GameCore::Definition::UnitReplace::UnitReplace()@plt>
    0x221defe: mov    rax,QWORD PTR [r14]
    0x221df01: xor    esi,esi
    0x221df03: mov    rdi,r14
    0x221df06: call   QWORD PTR [rax+0xf8]
    0x221df0c: mov    rdi,rbx
    0x221df0f: mov    esi,eax
    0x221df11: call   1f44f60 <GameCore::Definition::UnitReplace::SetDatabaseRowId(int)@plt>
    0x221df16: mov    rax,QWORD PTR [r14]
    0x221df19: mov    esi,0x1
    0x221df1e: mov    rdi,r14
    0x221df21: call   QWORD PTR [rax+0xe8]
    0x221df27: mov    rdi,rbx
    0x221df2a: mov    rsi,rax
    0x221df2d: call   1e85490 <GameCore::Definition::UnitReplace::SetCivUniqueUnitType(char const*)@plt>
    0x221df32: mov    rax,QWORD PTR [r14]
    0x221df35: mov    esi,0x2
    0x221df3a: mov    rdi,r14
    0x221df3d: call   QWORD PTR [rax+0xe8]
    0x221df43: mov    rdi,rbx
    0x221df46: mov    rsi,rax
    0x221df49: call   1ef5300 <GameCore::Definition::UnitReplace::SetReplacesUnitType(char const*)@plt>
    0x221df4e: mov    rax,rbx
    0x221df51: add    rsp,0x8
    0x221df55: pop    rbx
    0x221df56: pop    r14
    0x221df58: ret
    0x221df59: mov    r14,rax
    0x221df5c: mov    rdi,rbx
    0x221df5f: call   1e79f60 <operator delete(void*)@plt>
    0x221df64: mov    rdi,r14
    0x221df67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ded0";
}
// XP2 pending 0x221df70
const char * GameCore::Definition::UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221df70: lea    rax,[rip+0xc25362]        # 2e432d9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd6b9>
    0x221df77: ret
    */
    throw "TODO: reconstruct 0x221df70";
}
// XP2 pending 0x221df80
const char * GameCore::Definition::UnitReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221df80: lea    rax,[rip+0xc25374]        # 2e432fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd6db>
    0x221df87: ret
    */
    throw "TODO: reconstruct 0x221df80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder
// XP2 pending 0x23256d0
const char * GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23256d0: lea    rax,[rip+0xb333ff]        # 2e58ad6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22eb6>
    0x23256d7: ret
    */
    throw "TODO: reconstruct 0x23256d0";
}
// XP2 pending 0x23256e0
void GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference) {
    /* XP2 assembly
    0x23256e0: jmp    1f24980 <GameCore::Definition::UnitReplace::SetReplacementUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x23256e0";
}
#endif // XP2 scaffold
