
#if 0 // XP2 scaffold
// GameCore::Definition::ComplimentModifiers
// XP2 pending 0x222af10
GameCore::Definition::ComplimentModifiers::ComplimentModifiers() {
    /* XP2 assembly
    0x222af10: push   r15
    0x222af12: push   r14
    0x222af14: push   rbx
    0x222af15: mov    rbx,rdi
    0x222af18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222af1d: mov    rax,QWORD PTR [rip+0x18db38c]        # 3b062b0 <vtable for GameCore::Definition::ComplimentModifiers+0xe2008>
    0x222af24: add    rax,0x10
    0x222af28: mov    QWORD PTR [rbx],rax
    0x222af2b: lea    r14,[rbx+0x18]
    0x222af2f: mov    rdi,r14
    0x222af32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222af37: lea    rdi,[rbx+0x20]
    0x222af3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222af40: pop    rbx
    0x222af41: pop    r14
    0x222af43: pop    r15
    0x222af45: ret
    0x222af46: mov    r15,rax
    0x222af49: mov    rdi,r14
    0x222af4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222af51: jmp    222af56
    0x222af53: mov    r15,rax
    0x222af56: mov    rdi,rbx
    0x222af59: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222af5e: mov    rdi,r15
    0x222af61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222af10";
}
// XP2 pending 0x227a320
GameCore::Definition::ComplimentModifiers::~ComplimentModifiers() {
    /* XP2 assembly
    0x227a320: push   rbx
    0x227a321: mov    rbx,rdi
    0x227a324: mov    rax,QWORD PTR [rip+0x188bf85]        # 3b062b0 <vtable for GameCore::Definition::ComplimentModifiers+0xe2008>
    0x227a32b: add    rax,0x10
    0x227a32f: mov    QWORD PTR [rbx],rax
    0x227a332: lea    rdi,[rbx+0x20]
    0x227a336: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a33b: lea    rdi,[rbx+0x18]
    0x227a33f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a344: mov    rdi,rbx
    0x227a347: pop    rbx
    0x227a348: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a320";
}
// XP2 pending 0x227a350
GameCore::Definition::ComplimentModifiers::~ComplimentModifiers() {
    /* XP2 assembly
    0x227a350: push   rbx
    0x227a351: mov    rbx,rdi
    0x227a354: call   1e94330 <GameCore::Definition::ComplimentModifiers::~ComplimentModifiers()@plt>
    0x227a359: mov    rdi,rbx
    0x227a35c: pop    rbx
    0x227a35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a350";
}
// XP2 pending 0x228b7a0
int32 GameCore::Definition::ComplimentModifiers::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b7a0: mov    eax,DWORD PTR [rdi+0x10]
    0x228b7a3: ret
    */
    throw "TODO: reconstruct 0x228b7a0";
}
// XP2 pending 0x222af70
void GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222af70: mov    DWORD PTR [rdi+0x10],esi
    0x222af73: ret
    */
    throw "TODO: reconstruct 0x222af70";
}
// XP2 pending 0x22ba170
void GameCore::Definition::ComplimentModifiers::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ba170: mov    DWORD PTR [rdi+0x14],esi
    0x22ba173: ret
    */
    throw "TODO: reconstruct 0x22ba170";
}
// XP2 pending 0x21f0a90
void GameCore::Definition::ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0a90: add    rdi,0x18
    0x21f0a94: test   rsi,rsi
    0x21f0a97: je     21f0a9e
    0x21f0a99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0a9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f0a90";
}
// XP2 pending 0x21f0ab0
void GameCore::Definition::ComplimentModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f0ab0: add    rdi,0x20
    0x21f0ab4: test   rsi,rsi
    0x21f0ab7: je     21f0abe
    0x21f0ab9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0abe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f0ab0";
}
// XP2 pending 0x231b530
void GameCore::Definition::ComplimentModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b530: ret
    */
    throw "TODO: reconstruct 0x231b530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ComplimentModifiersCollectionBuilder
// XP2 pending 0x21f0ad0
GameCore::Definition::ComplimentModifiers * GameCore::Definition::ComplimentModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0ad0: push   r14
    0x21f0ad2: push   rbx
    0x21f0ad3: push   rax
    0x21f0ad4: mov    r14,rdi
    0x21f0ad7: mov    edi,0x28
    0x21f0adc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0ae1: mov    rbx,rax
    0x21f0ae4: xorps  xmm0,xmm0
    0x21f0ae7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f0aeb: movaps XMMWORD PTR [rbx],xmm0
    0x21f0aee: mov    QWORD PTR [rbx+0x20],0x0
    0x21f0af6: mov    rdi,rbx
    0x21f0af9: call   1f1e4a0 <GameCore::Definition::ComplimentModifiers::ComplimentModifiers()@plt>
    0x21f0afe: mov    rax,QWORD PTR [r14]
    0x21f0b01: xor    esi,esi
    0x21f0b03: mov    rdi,r14
    0x21f0b06: call   QWORD PTR [rax+0xf8]
    0x21f0b0c: mov    rdi,rbx
    0x21f0b0f: mov    esi,eax
    0x21f0b11: call   1f1f740 <GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int)@plt>
    0x21f0b16: mov    rax,QWORD PTR [r14]
    0x21f0b19: mov    esi,0x1
    0x21f0b1e: mov    rdi,r14
    0x21f0b21: call   QWORD PTR [rax+0xe8]
    0x21f0b27: mov    rdi,rbx
    0x21f0b2a: mov    rsi,rax
    0x21f0b2d: call   1eebab0 <GameCore::Definition::ComplimentModifiers::SetCommemorationType(char const*)@plt>
    0x21f0b32: mov    rax,QWORD PTR [r14]
    0x21f0b35: mov    esi,0x2
    0x21f0b3a: mov    rdi,r14
    0x21f0b3d: call   QWORD PTR [rax+0xe8]
    0x21f0b43: mov    rdi,rbx
    0x21f0b46: mov    rsi,rax
    0x21f0b49: call   1e7ef00 <GameCore::Definition::ComplimentModifiers::SetModifierId(char const*)@plt>
    0x21f0b4e: mov    rax,rbx
    0x21f0b51: add    rsp,0x8
    0x21f0b55: pop    rbx
    0x21f0b56: pop    r14
    0x21f0b58: ret
    0x21f0b59: mov    r14,rax
    0x21f0b5c: mov    rdi,rbx
    0x21f0b5f: call   1e79f60 <operator delete(void*)@plt>
    0x21f0b64: mov    rdi,r14
    0x21f0b67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f0ad0";
}
// XP2 pending 0x21f0b70
const char * GameCore::Definition::ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0b70: lea    rax,[rip+0xc47ae6]        # 2e3865d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2a3d>
    0x21f0b77: ret
    */
    throw "TODO: reconstruct 0x21f0b70";
}
// XP2 pending 0x21f0b80
const char * GameCore::Definition::ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0b80: lea    rax,[rip+0xc47aff]        # 2e38686 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2a66>
    0x21f0b87: ret
    */
    throw "TODO: reconstruct 0x21f0b80";
}
#endif // XP2 scaffold
