
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1
// XP2 pending 0x222e000
GameCore::Definition::DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1() {
    /* XP2 assembly
    0x222e000: push   r15
    0x222e002: push   r14
    0x222e004: push   rbx
    0x222e005: mov    rbx,rdi
    0x222e008: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e00d: mov    rax,QWORD PTR [rip+0x18e38a4]        # 3b118b8 <vtable for GameCore::Definition::DiplomaticVisibilitySource_XP1+0xed110>
    0x222e014: add    rax,0x10
    0x222e018: mov    QWORD PTR [rbx],rax
    0x222e01b: lea    r14,[rbx+0x20]
    0x222e01f: mov    rdi,r14
    0x222e022: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e027: lea    rdi,[rbx+0x28]
    0x222e02b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e030: pop    rbx
    0x222e031: pop    r14
    0x222e033: pop    r15
    0x222e035: ret
    0x222e036: mov    r15,rax
    0x222e039: mov    rdi,r14
    0x222e03c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e041: jmp    222e046
    0x222e043: mov    r15,rax
    0x222e046: mov    rdi,rbx
    0x222e049: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e04e: mov    rdi,r15
    0x222e051: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e000";
}
// XP2 pending 0x227ab60
GameCore::Definition::DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() {
    /* XP2 assembly
    0x227ab60: push   rbx
    0x227ab61: mov    rbx,rdi
    0x227ab64: mov    rax,QWORD PTR [rip+0x1896d4d]        # 3b118b8 <vtable for GameCore::Definition::DiplomaticVisibilitySource_XP1+0xed110>
    0x227ab6b: add    rax,0x10
    0x227ab6f: mov    QWORD PTR [rbx],rax
    0x227ab72: lea    rdi,[rbx+0x28]
    0x227ab76: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab7b: lea    rdi,[rbx+0x20]
    0x227ab7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab84: mov    rdi,rbx
    0x227ab87: pop    rbx
    0x227ab88: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ab60";
}
// XP2 pending 0x227ab90
GameCore::Definition::DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() {
    /* XP2 assembly
    0x227ab90: push   rbx
    0x227ab91: mov    rbx,rdi
    0x227ab94: call   1e7db50 <GameCore::Definition::DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1()@plt>
    0x227ab99: mov    rdi,rbx
    0x227ab9c: pop    rbx
    0x227ab9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ab90";
}
// XP2 pending 0x228cd90
int32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cd90: mov    eax,DWORD PTR [rdi+0x10]
    0x228cd93: ret
    */
    throw "TODO: reconstruct 0x228cd90";
}
// XP2 pending 0x222e060
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222e060: mov    DWORD PTR [rdi+0x10],esi
    0x222e063: ret
    */
    throw "TODO: reconstruct 0x222e060";
}
// XP2 pending 0x22c1b30
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c1b30: mov    DWORD PTR [rdi+0x14],esi
    0x22c1b33: ret
    */
    throw "TODO: reconstruct 0x22c1b30";
}
// XP2 pending 0x231b9e0
const char * GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231b9e0: add    rdi,0x20
    0x231b9e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b9e0";
}
// XP2 pending 0x21f4420
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char * tradePostTrait) {
    /* XP2 assembly
    0x21f4420: push   r14
    0x21f4422: push   rbx
    0x21f4423: push   rax
    0x21f4424: mov    rbx,rdi
    0x21f4427: test   rsi,rsi
    0x21f442a: je     21f4456
    0x21f442c: mov    r14,rsp
    0x21f442f: mov    rdi,r14
    0x21f4432: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4437: add    rbx,0x28
    0x21f443b: mov    rdi,rbx
    0x21f443e: mov    rsi,r14
    0x21f4441: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4446: mov    rdi,rsp
    0x21f4449: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f444e: add    rsp,0x8
    0x21f4452: pop    rbx
    0x21f4453: pop    r14
    0x21f4455: ret
    0x21f4456: add    rbx,0x28
    0x21f445a: mov    rdi,rbx
    0x21f445d: add    rsp,0x8
    0x21f4461: pop    rbx
    0x21f4462: pop    r14
    0x21f4464: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4469: mov    rbx,rax
    0x21f446c: mov    rdi,rsp
    0x21f446f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4474: mov    rdi,rbx
    0x21f4477: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f4420";
}
// XP2 pending 0x21f4480
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char * visibilitySourceType) {
    /* XP2 assembly
    0x21f4480: push   r14
    0x21f4482: push   rbx
    0x21f4483: push   rax
    0x21f4484: mov    rbx,rsi
    0x21f4487: mov    r14,rdi
    0x21f448a: lea    rdi,[r14+0x20]
    0x21f448e: test   rbx,rbx
    0x21f4491: je     21f44a5
    0x21f4493: mov    rsi,rbx
    0x21f4496: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f449b: mov    rdi,rbx
    0x21f449e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f44a3: jmp    21f44ac
    0x21f44a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f44aa: xor    eax,eax
    0x21f44ac: mov    DWORD PTR [r14+0x18],eax
    0x21f44b0: add    rsp,0x8
    0x21f44b4: pop    rbx
    0x21f44b5: pop    r14
    0x21f44b7: ret
    */
    throw "TODO: reconstruct 0x21f4480";
}
// XP2 pending 0x228cdb0
void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference) {
    /* XP2 assembly
    0x228cdb0: mov    QWORD PTR [rdi+0x38],rsi
    0x228cdb4: ret
    */
    throw "TODO: reconstruct 0x228cdb0";
}
// XP2 pending 0x231b9b0
void GameCore::Definition::DiplomaticVisibilitySource_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b9b0: push   r14
    0x231b9b2: push   rbx
    0x231b9b3: push   rax
    0x231b9b4: mov    r14,rsi
    0x231b9b7: mov    rbx,rdi
    0x231b9ba: call   1fa8430 <GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeName() const@plt>
    0x231b9bf: mov    rdi,rbx
    0x231b9c2: mov    rsi,r14
    0x231b9c5: mov    rdx,rax
    0x231b9c8: add    rsp,0x8
    0x231b9cc: pop    rbx
    0x231b9cd: pop    r14
    0x231b9cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder
// XP2 pending 0x21f44c0
GameCore::Definition::DiplomaticVisibilitySource_XP1 * GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f44c0: push   r14
    0x21f44c2: push   rbx
    0x21f44c3: push   rax
    0x21f44c4: mov    r14,rdi
    0x21f44c7: mov    edi,0x40
    0x21f44cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f44d1: mov    rbx,rax
    0x21f44d4: xorps  xmm0,xmm0
    0x21f44d7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f44db: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f44df: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f44e3: movaps XMMWORD PTR [rbx],xmm0
    0x21f44e6: mov    rdi,rbx
    0x21f44e9: call   1e29810 <GameCore::Definition::DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1()@plt>
    0x21f44ee: mov    rax,QWORD PTR [r14]
    0x21f44f1: xor    esi,esi
    0x21f44f3: mov    rdi,r14
    0x21f44f6: call   QWORD PTR [rax+0xf8]
    0x21f44fc: mov    rdi,rbx
    0x21f44ff: mov    esi,eax
    0x21f4501: call   1ed8d50 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int)@plt>
    0x21f4506: mov    rax,QWORD PTR [r14]
    0x21f4509: mov    esi,0x1
    0x21f450e: mov    rdi,r14
    0x21f4511: call   QWORD PTR [rax+0xd0]
    0x21f4517: cmp    eax,0x5
    0x21f451a: jne    21f4523
    0x21f451c: xor    esi,esi
    0x21f451e: mov    rdi,rbx
    0x21f4521: jmp    21f453a
    0x21f4523: mov    rax,QWORD PTR [r14]
    0x21f4526: mov    esi,0x1
    0x21f452b: mov    rdi,r14
    0x21f452e: call   QWORD PTR [rax+0xe8]
    0x21f4534: mov    rdi,rbx
    0x21f4537: mov    rsi,rax
    0x21f453a: call   1e6e0b0 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetTradePostTrait(char const*)@plt>
    0x21f453f: mov    rax,QWORD PTR [r14]
    0x21f4542: mov    esi,0x2
    0x21f4547: mov    rdi,r14
    0x21f454a: call   QWORD PTR [rax+0xe8]
    0x21f4550: mov    rdi,rbx
    0x21f4553: mov    rsi,rax
    0x21f4556: call   1f91510 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(char const*)@plt>
    0x21f455b: mov    rax,rbx
    0x21f455e: add    rsp,0x8
    0x21f4562: pop    rbx
    0x21f4563: pop    r14
    0x21f4565: ret
    0x21f4566: mov    r14,rax
    0x21f4569: mov    rdi,rbx
    0x21f456c: call   1e79f60 <operator delete(void*)@plt>
    0x21f4571: mov    rdi,r14
    0x21f4574: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f44c0";
}
// XP2 pending 0x21f4580
const char * GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f4580: lea    rax,[rip+0xc45217]        # 2e3979e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3b7e>
    0x21f4587: ret
    */
    throw "TODO: reconstruct 0x21f4580";
}
// XP2 pending 0x21f4590
const char * GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f4590: lea    rax,[rip+0xc4523c]        # 2e397d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3bb3>
    0x21f4597: ret
    */
    throw "TODO: reconstruct 0x21f4590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder
// XP2 pending 0x228cd60
const char * GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cd60: lea    rax,[rip+0xbbd1bb]        # 2e49f22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14302>
    0x228cd67: ret
    */
    throw "TODO: reconstruct 0x228cd60";
}
// XP2 pending 0x228cda0
void GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference) {
    /* XP2 assembly
    0x228cda0: jmp    1e60ee0 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x228cda0";
}
#endif // XP2 scaffold
