
#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernment
// XP2 pending 0x226fce0
GameCore::Definition::StartingGovernment::StartingGovernment() {
    /* XP2 assembly
    0x226fce0: push   r15
    0x226fce2: push   r14
    0x226fce4: push   rbx
    0x226fce5: mov    rbx,rdi
    0x226fce8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226fced: mov    rax,QWORD PTR [rip+0x189aa04]        # 3b0a6f8 <vtable for GameCore::Definition::StartingGovernment+0xe2e10>
    0x226fcf4: add    rax,0x10
    0x226fcf8: mov    QWORD PTR [rbx],rax
    0x226fcfb: lea    r14,[rbx+0x18]
    0x226fcff: mov    rdi,r14
    0x226fd02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fd07: lea    rdi,[rbx+0x20]
    0x226fd0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fd10: pop    rbx
    0x226fd11: pop    r14
    0x226fd13: pop    r15
    0x226fd15: ret
    0x226fd16: mov    r15,rax
    0x226fd19: mov    rdi,r14
    0x226fd1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226fd21: jmp    226fd26
    0x226fd23: mov    r15,rax
    0x226fd26: mov    rdi,rbx
    0x226fd29: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226fd2e: mov    rdi,r15
    0x226fd31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fce0";
}
// XP2 pending 0x2280780
GameCore::Definition::StartingGovernment::~StartingGovernment() {
    /* XP2 assembly
    0x2280780: push   rbx
    0x2280781: mov    rbx,rdi
    0x2280784: mov    rax,QWORD PTR [rip+0x1889f6d]        # 3b0a6f8 <vtable for GameCore::Definition::StartingGovernment+0xe2e10>
    0x228078b: add    rax,0x10
    0x228078f: mov    QWORD PTR [rbx],rax
    0x2280792: lea    rdi,[rbx+0x20]
    0x2280796: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228079b: lea    rdi,[rbx+0x18]
    0x228079f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22807a4: mov    rdi,rbx
    0x22807a7: pop    rbx
    0x22807a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280780";
}
// XP2 pending 0x22807b0
GameCore::Definition::StartingGovernment::~StartingGovernment() {
    /* XP2 assembly
    0x22807b0: push   rbx
    0x22807b1: mov    rbx,rdi
    0x22807b4: call   1e6b5a0 <GameCore::Definition::StartingGovernment::~StartingGovernment()@plt>
    0x22807b9: mov    rdi,rbx
    0x22807bc: pop    rbx
    0x22807bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22807b0";
}
// XP2 pending 0x2291e70
int32 GameCore::Definition::StartingGovernment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291e70: mov    eax,DWORD PTR [rdi+0x10]
    0x2291e73: ret
    */
    throw "TODO: reconstruct 0x2291e70";
}
// XP2 pending 0x226fd40
void GameCore::Definition::StartingGovernment::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226fd40: mov    DWORD PTR [rdi+0x10],esi
    0x226fd43: ret
    */
    throw "TODO: reconstruct 0x226fd40";
}
// XP2 pending 0x2308230
void GameCore::Definition::StartingGovernment::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2308230: mov    DWORD PTR [rdi+0x14],esi
    0x2308233: ret
    */
    throw "TODO: reconstruct 0x2308230";
}
// XP2 pending 0x226fd50
void GameCore::Definition::StartingGovernment::SetIsChange(bool change) {
    /* XP2 assembly
    0x226fd50: mov    al,BYTE PTR [rdi+0x28]
    0x226fd53: and    al,0xfe
    0x226fd55: or     al,sil
    0x226fd58: mov    BYTE PTR [rdi+0x28],al
    0x226fd5b: ret
    */
    throw "TODO: reconstruct 0x226fd50";
}
// XP2 pending 0x2218aa0
void GameCore::Definition::StartingGovernment::SetEra(const char * era) {
    /* XP2 assembly
    0x2218aa0: add    rdi,0x18
    0x2218aa4: test   rsi,rsi
    0x2218aa7: je     2218aae
    0x2218aa9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2218aae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218aa0";
}
// XP2 pending 0x2218ac0
void GameCore::Definition::StartingGovernment::SetGovernment(const char * government) {
    /* XP2 assembly
    0x2218ac0: add    rdi,0x20
    0x2218ac4: test   rsi,rsi
    0x2218ac7: je     2218ace
    0x2218ac9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2218ace: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218ac0";
}
// XP2 pending 0x23212f0
void GameCore::Definition::StartingGovernment::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212f0: mov    QWORD PTR [rdi+0x30],rsi
    0x23212f4: ret
    */
    throw "TODO: reconstruct 0x23212f0";
}
// XP2 pending 0x2321320
void GameCore::Definition::StartingGovernment::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2321320: mov    QWORD PTR [rdi+0x38],rsi
    0x2321324: ret
    */
    throw "TODO: reconstruct 0x2321320";
}
// XP2 pending 0x231e6e0
void GameCore::Definition::StartingGovernment::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e6e0: ret
    */
    throw "TODO: reconstruct 0x231e6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentCollectionBuilder
// XP2 pending 0x2218ae0
GameCore::Definition::StartingGovernment * GameCore::Definition::StartingGovernmentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218ae0: push   r14
    0x2218ae2: push   rbx
    0x2218ae3: push   rax
    0x2218ae4: mov    r14,rdi
    0x2218ae7: mov    edi,0x40
    0x2218aec: call   1e72570 <operator new(unsigned long)@plt>
    0x2218af1: mov    rbx,rax
    0x2218af4: xorps  xmm0,xmm0
    0x2218af7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218afb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2218aff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218b03: movaps XMMWORD PTR [rbx],xmm0
    0x2218b06: mov    rdi,rbx
    0x2218b09: call   1f94550 <GameCore::Definition::StartingGovernment::StartingGovernment()@plt>
    0x2218b0e: mov    rax,QWORD PTR [r14]
    0x2218b11: xor    esi,esi
    0x2218b13: mov    rdi,r14
    0x2218b16: call   QWORD PTR [rax+0xf8]
    0x2218b1c: mov    rdi,rbx
    0x2218b1f: mov    esi,eax
    0x2218b21: call   1e0bf80 <GameCore::Definition::StartingGovernment::SetDatabaseRowId(int)@plt>
    0x2218b26: mov    rax,QWORD PTR [r14]
    0x2218b29: mov    esi,0x1
    0x2218b2e: mov    rdi,r14
    0x2218b31: call   QWORD PTR [rax+0xf0]
    0x2218b37: movzx  esi,al
    0x2218b3a: mov    rdi,rbx
    0x2218b3d: call   1e44df0 <GameCore::Definition::StartingGovernment::SetIsChange(bool)@plt>
    0x2218b42: mov    rax,QWORD PTR [r14]
    0x2218b45: mov    esi,0x2
    0x2218b4a: mov    rdi,r14
    0x2218b4d: call   QWORD PTR [rax+0xe8]
    0x2218b53: mov    rdi,rbx
    0x2218b56: mov    rsi,rax
    0x2218b59: call   1f43e10 <GameCore::Definition::StartingGovernment::SetEra(char const*)@plt>
    0x2218b5e: mov    rax,QWORD PTR [r14]
    0x2218b61: mov    esi,0x3
    0x2218b66: mov    rdi,r14
    0x2218b69: call   QWORD PTR [rax+0xe8]
    0x2218b6f: mov    rdi,rbx
    0x2218b72: mov    rsi,rax
    0x2218b75: call   1f0de60 <GameCore::Definition::StartingGovernment::SetGovernment(char const*)@plt>
    0x2218b7a: mov    rax,rbx
    0x2218b7d: add    rsp,0x8
    0x2218b81: pop    rbx
    0x2218b82: pop    r14
    0x2218b84: ret
    0x2218b85: mov    r14,rax
    0x2218b88: mov    rdi,rbx
    0x2218b8b: call   1e79f60 <operator delete(void*)@plt>
    0x2218b90: mov    rdi,r14
    0x2218b93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218ae0";
}
// XP2 pending 0x2218ba0
const char * GameCore::Definition::StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218ba0: lea    rax,[rip+0xc29114]        # 2e41cbb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc09b>
    0x2218ba7: ret
    */
    throw "TODO: reconstruct 0x2218ba0";
}
// XP2 pending 0x2218bb0
const char * GameCore::Definition::StartingGovernmentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218bb0: lea    rax,[rip+0xc2912d]        # 2e41ce4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc0c4>
    0x2218bb7: ret
    */
    throw "TODO: reconstruct 0x2218bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder
// XP2 pending 0x23212d0
const char * GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23212d0: lea    rax,[rip+0xb34bc0]        # 2e55e97 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20277>
    0x23212d7: ret
    */
    throw "TODO: reconstruct 0x23212d0";
}
// XP2 pending 0x23212e0
void GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212e0: jmp    1f281e0 <GameCore::Definition::StartingGovernment::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x23212e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder
// XP2 pending 0x2321300
const char * GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321300: lea    rax,[rip+0xb34c1d]        # 2e55f24 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20304>
    0x2321307: ret
    */
    throw "TODO: reconstruct 0x2321300";
}
// XP2 pending 0x2321310
void GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2321310: jmp    1ed4ca0 <GameCore::Definition::StartingGovernment::SetGovernmentReference(GameCore::Definition::Government const*)@plt>
    */
    throw "TODO: reconstruct 0x2321310";
}
#endif // XP2 scaffold
