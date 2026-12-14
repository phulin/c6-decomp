
#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChange
// XP2 pending 0x2239640
GameCore::Definition::GreatWork_YieldChange::GreatWork_YieldChange() {
    /* XP2 assembly
    0x2239640: push   r15
    0x2239642: push   r14
    0x2239644: push   rbx
    0x2239645: mov    rbx,rdi
    0x2239648: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223964d: mov    rax,QWORD PTR [rip+0x18de28c]        # 3b178e0 <vtable for GameCore::Definition::GreatWork_YieldChange+0xf2078>
    0x2239654: add    rax,0x10
    0x2239658: mov    QWORD PTR [rbx],rax
    0x223965b: lea    r14,[rbx+0x20]
    0x223965f: mov    rdi,r14
    0x2239662: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239667: lea    rdi,[rbx+0x28]
    0x223966b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239670: pop    rbx
    0x2239671: pop    r14
    0x2239673: pop    r15
    0x2239675: ret
    0x2239676: mov    r15,rax
    0x2239679: mov    rdi,r14
    0x223967c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239681: jmp    2239686
    0x2239683: mov    r15,rax
    0x2239686: mov    rdi,rbx
    0x2239689: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223968e: mov    rdi,r15
    0x2239691: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239640";
}
// XP2 pending 0x227d090
GameCore::Definition::GreatWork_YieldChange::~GreatWork_YieldChange() {
    /* XP2 assembly
    0x227d090: push   rbx
    0x227d091: mov    rbx,rdi
    0x227d094: mov    rax,QWORD PTR [rip+0x189a845]        # 3b178e0 <vtable for GameCore::Definition::GreatWork_YieldChange+0xf2078>
    0x227d09b: add    rax,0x10
    0x227d09f: mov    QWORD PTR [rbx],rax
    0x227d0a2: lea    rdi,[rbx+0x28]
    0x227d0a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d0ab: lea    rdi,[rbx+0x20]
    0x227d0af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d0b4: mov    rdi,rbx
    0x227d0b7: pop    rbx
    0x227d0b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d090";
}
// XP2 pending 0x227d0c0
GameCore::Definition::GreatWork_YieldChange::~GreatWork_YieldChange() {
    /* XP2 assembly
    0x227d0c0: push   rbx
    0x227d0c1: mov    rbx,rdi
    0x227d0c4: call   1e174b0 <GameCore::Definition::GreatWork_YieldChange::~GreatWork_YieldChange()@plt>
    0x227d0c9: mov    rdi,rbx
    0x227d0cc: pop    rbx
    0x227d0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d0c0";
}
// XP2 pending 0x22965a0
int32 GameCore::Definition::GreatWork_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22965a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22965a3: ret
    */
    throw "TODO: reconstruct 0x22965a0";
}
// XP2 pending 0x22396a0
void GameCore::Definition::GreatWork_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22396a0: mov    DWORD PTR [rdi+0x10],esi
    0x22396a3: ret
    */
    throw "TODO: reconstruct 0x22396a0";
}
// XP2 pending 0x22da3b0
void GameCore::Definition::GreatWork_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22da3b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da3b3: ret
    */
    throw "TODO: reconstruct 0x22da3b0";
}
// XP2 pending 0x21fe280
void GameCore::Definition::GreatWork_YieldChange::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fe280: add    rdi,0x20
    0x21fe284: test   rsi,rsi
    0x21fe287: je     21fe28e
    0x21fe289: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe28e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fe280";
}
// XP2 pending 0x22396b0
void GameCore::Definition::GreatWork_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x22396b0: mov    DWORD PTR [rdi+0x18],esi
    0x22396b3: ret
    */
    throw "TODO: reconstruct 0x22396b0";
}
// XP2 pending 0x21fe2a0
void GameCore::Definition::GreatWork_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21fe2a0: add    rdi,0x28
    0x21fe2a4: test   rsi,rsi
    0x21fe2a7: je     21fe2ae
    0x21fe2a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe2ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fe2a0";
}
// XP2 pending 0x2296a30
void GameCore::Definition::GreatWork_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2296a30: mov    QWORD PTR [rdi+0x30],rsi
    0x2296a34: ret
    */
    throw "TODO: reconstruct 0x2296a30";
}
// XP2 pending 0x231c850
void GameCore::Definition::GreatWork_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c850: ret
    */
    throw "TODO: reconstruct 0x231c850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChangeCollectionBuilder
// XP2 pending 0x21fe2c0
GameCore::Definition::GreatWork_YieldChange * GameCore::Definition::GreatWork_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe2c0: push   r14
    0x21fe2c2: push   rbx
    0x21fe2c3: push   rax
    0x21fe2c4: mov    r14,rdi
    0x21fe2c7: mov    edi,0x38
    0x21fe2cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe2d1: mov    rbx,rax
    0x21fe2d4: xorps  xmm0,xmm0
    0x21fe2d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fe2db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe2df: movaps XMMWORD PTR [rbx],xmm0
    0x21fe2e2: mov    QWORD PTR [rbx+0x30],0x0
    0x21fe2ea: mov    rdi,rbx
    0x21fe2ed: call   1f3e9c0 <GameCore::Definition::GreatWork_YieldChange::GreatWork_YieldChange()@plt>
    0x21fe2f2: mov    rax,QWORD PTR [r14]
    0x21fe2f5: xor    esi,esi
    0x21fe2f7: mov    rdi,r14
    0x21fe2fa: call   QWORD PTR [rax+0xf8]
    0x21fe300: mov    rdi,rbx
    0x21fe303: mov    esi,eax
    0x21fe305: call   1f23220 <GameCore::Definition::GreatWork_YieldChange::SetDatabaseRowId(int)@plt>
    0x21fe30a: mov    rax,QWORD PTR [r14]
    0x21fe30d: mov    esi,0x1
    0x21fe312: mov    rdi,r14
    0x21fe315: call   QWORD PTR [rax+0xe8]
    0x21fe31b: mov    rdi,rbx
    0x21fe31e: mov    rsi,rax
    0x21fe321: call   1f459d0 <GameCore::Definition::GreatWork_YieldChange::SetGreatWorkType(char const*)@plt>
    0x21fe326: mov    rax,QWORD PTR [r14]
    0x21fe329: mov    esi,0x2
    0x21fe32e: mov    rdi,r14
    0x21fe331: call   QWORD PTR [rax+0xf8]
    0x21fe337: mov    rdi,rbx
    0x21fe33a: mov    esi,eax
    0x21fe33c: call   1e31590 <GameCore::Definition::GreatWork_YieldChange::SetYieldChange(int)@plt>
    0x21fe341: mov    rax,QWORD PTR [r14]
    0x21fe344: mov    esi,0x3
    0x21fe349: mov    rdi,r14
    0x21fe34c: call   QWORD PTR [rax+0xe8]
    0x21fe352: mov    rdi,rbx
    0x21fe355: mov    rsi,rax
    0x21fe358: call   1e21770 <GameCore::Definition::GreatWork_YieldChange::SetYieldType(char const*)@plt>
    0x21fe35d: mov    rax,rbx
    0x21fe360: add    rsp,0x8
    0x21fe364: pop    rbx
    0x21fe365: pop    r14
    0x21fe367: ret
    0x21fe368: mov    r14,rax
    0x21fe36b: mov    rdi,rbx
    0x21fe36e: call   1e79f60 <operator delete(void*)@plt>
    0x21fe373: mov    rdi,r14
    0x21fe376: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe2c0";
}
// XP2 pending 0x21fe380
const char * GameCore::Definition::GreatWork_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe380: lea    rax,[rip+0xc3e610]        # 2e3c997 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6d77>
    0x21fe387: ret
    */
    throw "TODO: reconstruct 0x21fe380";
}
// XP2 pending 0x21fe390
const char * GameCore::Definition::GreatWork_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe390: lea    rax,[rip+0xc3e62c]        # 2e3c9c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6da3>
    0x21fe397: ret
    */
    throw "TODO: reconstruct 0x21fe390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x22969f0
const char * GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22969f0: lea    rax,[rip+0xbb804e]        # 2e4ea45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18e25>
    0x22969f7: ret
    */
    throw "TODO: reconstruct 0x22969f0";
}
// XP2 pending 0x2296a20
void GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2296a20: jmp    1e8da70 <GameCore::Definition::GreatWork_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2296a20";
}
#endif // XP2 scaffold
