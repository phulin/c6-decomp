
#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivic
// XP2 pending 0x226fa70
GameCore::Definition::StartingCivic::StartingCivic() {
    /* XP2 assembly
    0x226fa70: push   r15
    0x226fa72: push   r14
    0x226fa74: push   rbx
    0x226fa75: mov    rbx,rdi
    0x226fa78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226fa7d: mov    rax,QWORD PTR [rip+0x18aae84]        # 3b1a908 <vtable for GameCore::Definition::StartingCivic+0xf3060>
    0x226fa84: add    rax,0x10
    0x226fa88: mov    QWORD PTR [rbx],rax
    0x226fa8b: lea    r14,[rbx+0x18]
    0x226fa8f: mov    rdi,r14
    0x226fa92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fa97: lea    rdi,[rbx+0x20]
    0x226fa9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226faa0: pop    rbx
    0x226faa1: pop    r14
    0x226faa3: pop    r15
    0x226faa5: ret
    0x226faa6: mov    r15,rax
    0x226faa9: mov    rdi,r14
    0x226faac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226fab1: jmp    226fab6
    0x226fab3: mov    r15,rax
    0x226fab6: mov    rdi,rbx
    0x226fab9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226fabe: mov    rdi,r15
    0x226fac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fa70";
}
// XP2 pending 0x2280730
GameCore::Definition::StartingCivic::~StartingCivic() {
    /* XP2 assembly
    0x2280730: push   rbx
    0x2280731: mov    rbx,rdi
    0x2280734: mov    rax,QWORD PTR [rip+0x189a1cd]        # 3b1a908 <vtable for GameCore::Definition::StartingCivic+0xf3060>
    0x228073b: add    rax,0x10
    0x228073f: mov    QWORD PTR [rbx],rax
    0x2280742: lea    rdi,[rbx+0x20]
    0x2280746: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228074b: lea    rdi,[rbx+0x18]
    0x228074f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280754: mov    rdi,rbx
    0x2280757: pop    rbx
    0x2280758: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280730";
}
// XP2 pending 0x2280760
GameCore::Definition::StartingCivic::~StartingCivic() {
    /* XP2 assembly
    0x2280760: push   rbx
    0x2280761: mov    rbx,rdi
    0x2280764: call   1e132e0 <GameCore::Definition::StartingCivic::~StartingCivic()@plt>
    0x2280769: mov    rdi,rbx
    0x228076c: pop    rbx
    0x228076d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280760";
}
// XP2 pending 0x22892e0
int32 GameCore::Definition::StartingCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22892e0: mov    eax,DWORD PTR [rdi+0x10]
    0x22892e3: ret
    */
    throw "TODO: reconstruct 0x22892e0";
}
// XP2 pending 0x226fad0
void GameCore::Definition::StartingCivic::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226fad0: mov    DWORD PTR [rdi+0x10],esi
    0x226fad3: ret
    */
    throw "TODO: reconstruct 0x226fad0";
}
// XP2 pending 0x2307f30
void GameCore::Definition::StartingCivic::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2307f30: mov    DWORD PTR [rdi+0x14],esi
    0x2307f33: ret
    */
    throw "TODO: reconstruct 0x2307f30";
}
// XP2 pending 0x22189a0
void GameCore::Definition::StartingCivic::SetCivic(const char * civic) {
    /* XP2 assembly
    0x22189a0: add    rdi,0x18
    0x22189a4: test   rsi,rsi
    0x22189a7: je     22189ae
    0x22189a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22189ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22189a0";
}
// XP2 pending 0x22189c0
void GameCore::Definition::StartingCivic::SetEra(const char * era) {
    /* XP2 assembly
    0x22189c0: add    rdi,0x20
    0x22189c4: test   rsi,rsi
    0x22189c7: je     22189ce
    0x22189c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22189ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22189c0";
}
// XP2 pending 0x2321290
void GameCore::Definition::StartingCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321290: mov    QWORD PTR [rdi+0x28],rsi
    0x2321294: ret
    */
    throw "TODO: reconstruct 0x2321290";
}
// XP2 pending 0x23212c0
void GameCore::Definition::StartingCivic::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212c0: mov    QWORD PTR [rdi+0x30],rsi
    0x23212c4: ret
    */
    throw "TODO: reconstruct 0x23212c0";
}
// XP2 pending 0x231e6b0
void GameCore::Definition::StartingCivic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e6b0: ret
    */
    throw "TODO: reconstruct 0x231e6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicCivicReferencePropertyBuilder
// XP2 pending 0x2321270
const char * GameCore::Definition::StartingCivicCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321270: lea    rax,[rip+0xb34b0a]        # 2e55d81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20161>
    0x2321277: ret
    */
    throw "TODO: reconstruct 0x2321270";
}
// XP2 pending 0x2321280
void GameCore::Definition::StartingCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321280: jmp    1f5dc30 <GameCore::Definition::StartingCivic::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2321280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicCollectionBuilder
// XP2 pending 0x22189e0
GameCore::Definition::StartingCivic * GameCore::Definition::StartingCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22189e0: push   r14
    0x22189e2: push   rbx
    0x22189e3: push   rax
    0x22189e4: mov    r14,rdi
    0x22189e7: mov    edi,0x38
    0x22189ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22189f1: mov    rbx,rax
    0x22189f4: xorps  xmm0,xmm0
    0x22189f7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22189fb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22189ff: movaps XMMWORD PTR [rbx],xmm0
    0x2218a02: mov    QWORD PTR [rbx+0x30],0x0
    0x2218a0a: mov    rdi,rbx
    0x2218a0d: call   1e95a30 <GameCore::Definition::StartingCivic::StartingCivic()@plt>
    0x2218a12: mov    rax,QWORD PTR [r14]
    0x2218a15: xor    esi,esi
    0x2218a17: mov    rdi,r14
    0x2218a1a: call   QWORD PTR [rax+0xf8]
    0x2218a20: mov    rdi,rbx
    0x2218a23: mov    esi,eax
    0x2218a25: call   1ec4ee0 <GameCore::Definition::StartingCivic::SetDatabaseRowId(int)@plt>
    0x2218a2a: mov    rax,QWORD PTR [r14]
    0x2218a2d: mov    esi,0x1
    0x2218a32: mov    rdi,r14
    0x2218a35: call   QWORD PTR [rax+0xe8]
    0x2218a3b: mov    rdi,rbx
    0x2218a3e: mov    rsi,rax
    0x2218a41: call   1f80cb0 <GameCore::Definition::StartingCivic::SetCivic(char const*)@plt>
    0x2218a46: mov    rax,QWORD PTR [r14]
    0x2218a49: mov    esi,0x2
    0x2218a4e: mov    rdi,r14
    0x2218a51: call   QWORD PTR [rax+0xe8]
    0x2218a57: mov    rdi,rbx
    0x2218a5a: mov    rsi,rax
    0x2218a5d: call   1f7a770 <GameCore::Definition::StartingCivic::SetEra(char const*)@plt>
    0x2218a62: mov    rax,rbx
    0x2218a65: add    rsp,0x8
    0x2218a69: pop    rbx
    0x2218a6a: pop    r14
    0x2218a6c: ret
    0x2218a6d: mov    r14,rax
    0x2218a70: mov    rdi,rbx
    0x2218a73: call   1e79f60 <operator delete(void*)@plt>
    0x2218a78: mov    rdi,r14
    0x2218a7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22189e0";
}
// XP2 pending 0x2218a80
const char * GameCore::Definition::StartingCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218a80: lea    rax,[rip+0xc291d4]        # 2e41c5b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc03b>
    0x2218a87: ret
    */
    throw "TODO: reconstruct 0x2218a80";
}
// XP2 pending 0x2218a90
const char * GameCore::Definition::StartingCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218a90: lea    rax,[rip+0xc291e8]        # 2e41c7f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc05f>
    0x2218a97: ret
    */
    throw "TODO: reconstruct 0x2218a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicEraReferencePropertyBuilder
// XP2 pending 0x23212a0
const char * GameCore::Definition::StartingCivicEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23212a0: lea    rax,[rip+0xb34b68]        # 2e55e0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x201ef>
    0x23212a7: ret
    */
    throw "TODO: reconstruct 0x23212a0";
}
// XP2 pending 0x23212b0
void GameCore::Definition::StartingCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212b0: jmp    1f88960 <GameCore::Definition::StartingCivic::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x23212b0";
}
#endif // XP2 scaffold
