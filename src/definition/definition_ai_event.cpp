
#if 0 // XP2 scaffold
// GameCore::Definition::AiEvent
// XP2 pending 0x2221480
GameCore::Definition::AiEvent::AiEvent() {
    /* XP2 assembly
    0x2221480: push   r14
    0x2221482: push   rbx
    0x2221483: push   rax
    0x2221484: mov    rbx,rdi
    0x2221487: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222148c: mov    rax,QWORD PTR [rip+0x18f25bd]        # 3b13a50 <vtable for GameCore::Definition::AiEvent+0xf04e8>
    0x2221493: add    rax,0x10
    0x2221497: mov    QWORD PTR [rbx],rax
    0x222149a: lea    rdi,[rbx+0x20]
    0x222149e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22214a3: add    rsp,0x8
    0x22214a7: pop    rbx
    0x22214a8: pop    r14
    0x22214aa: ret
    0x22214ab: mov    r14,rax
    0x22214ae: mov    rdi,rbx
    0x22214b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22214b6: mov    rdi,r14
    0x22214b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221480";
}
// XP2 pending 0x22783f0
GameCore::Definition::AiEvent::~AiEvent() {
    /* XP2 assembly
    0x22783f0: push   rbx
    0x22783f1: mov    rbx,rdi
    0x22783f4: mov    rax,QWORD PTR [rip+0x189b655]        # 3b13a50 <vtable for GameCore::Definition::AiEvent+0xf04e8>
    0x22783fb: add    rax,0x10
    0x22783ff: mov    QWORD PTR [rbx],rax
    0x2278402: lea    rdi,[rbx+0x20]
    0x2278406: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227840b: mov    rdi,rbx
    0x227840e: pop    rbx
    0x227840f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22783f0";
}
// XP2 pending 0x2278420
GameCore::Definition::AiEvent::~AiEvent() {
    /* XP2 assembly
    0x2278420: push   rbx
    0x2278421: mov    rbx,rdi
    0x2278424: call   1ea5d30 <GameCore::Definition::AiEvent::~AiEvent()@plt>
    0x2278429: mov    rdi,rbx
    0x227842c: pop    rbx
    0x227842d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278420";
}
// XP2 pending 0x23236f0
int32 GameCore::Definition::AiEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23236f0: mov    eax,DWORD PTR [rdi+0x10]
    0x23236f3: ret
    */
    throw "TODO: reconstruct 0x23236f0";
}
// XP2 pending 0x22214c0
void GameCore::Definition::AiEvent::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22214c0: mov    DWORD PTR [rdi+0x10],esi
    0x22214c3: ret
    */
    throw "TODO: reconstruct 0x22214c0";
}
// XP2 pending 0x2112150
uint32 GameCore::Definition::AiEvent::GetCollectionIndex() const {
    /* XP2 assembly
    0x2112150: mov    eax,DWORD PTR [rdi+0x14]
    0x2112153: ret
    */
    throw "TODO: reconstruct 0x2112150";
}
// XP2 pending 0x22a8760
void GameCore::Definition::AiEvent::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a8760: mov    DWORD PTR [rdi+0x14],esi
    0x22a8763: ret
    */
    throw "TODO: reconstruct 0x22a8760";
}
// XP2 pending 0x22a8c80
uint32 GameCore::Definition::AiEvent::GetTypeHash() const {
    /* XP2 assembly
    0x22a8c80: mov    eax,DWORD PTR [rdi+0x18]
    0x22a8c83: ret
    */
    throw "TODO: reconstruct 0x22a8c80";
}
// XP2 pending 0x231aab0
const char * GameCore::Definition::AiEvent::GetTypeName() const {
    /* XP2 assembly
    0x231aab0: add    rdi,0x20
    0x231aab4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231aab0";
}
// XP2 pending 0x26e6190
const char * GameCore::Definition::AiEvent::GetEventType() const {
    /* XP2 assembly
    0x26e6190: add    rdi,0x20
    0x26e6194: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e6190";
}
// XP2 pending 0x21e8770
void GameCore::Definition::AiEvent::SetEventType(const char * eventType) {
    /* XP2 assembly
    0x21e8770: push   r14
    0x21e8772: push   rbx
    0x21e8773: push   rax
    0x21e8774: mov    rbx,rsi
    0x21e8777: mov    r14,rdi
    0x21e877a: lea    rdi,[r14+0x20]
    0x21e877e: test   rbx,rbx
    0x21e8781: je     21e8795
    0x21e8783: mov    rsi,rbx
    0x21e8786: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e878b: mov    rdi,rbx
    0x21e878e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8793: jmp    21e879c
    0x21e8795: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e879a: xor    eax,eax
    0x21e879c: mov    DWORD PTR [r14+0x18],eax
    0x21e87a0: add    rsp,0x8
    0x21e87a4: pop    rbx
    0x21e87a5: pop    r14
    0x21e87a7: ret
    */
    throw "TODO: reconstruct 0x21e8770";
}
// XP2 pending 0x231aa80
void GameCore::Definition::AiEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aa80: push   r14
    0x231aa82: push   rbx
    0x231aa83: push   rax
    0x231aa84: mov    r14,rsi
    0x231aa87: mov    rbx,rdi
    0x231aa8a: call   1f84c80 <GameCore::Definition::AiEvent::GetTypeName() const@plt>
    0x231aa8f: mov    rdi,rbx
    0x231aa92: mov    rsi,r14
    0x231aa95: mov    rdx,rax
    0x231aa98: add    rsp,0x8
    0x231aa9c: pop    rbx
    0x231aa9d: pop    r14
    0x231aa9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231aa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiEventCollectionBuilder
// XP2 pending 0x21e87b0
GameCore::Definition::AiEvent * GameCore::Definition::AiEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e87b0: push   r14
    0x21e87b2: push   rbx
    0x21e87b3: push   rax
    0x21e87b4: mov    r14,rdi
    0x21e87b7: mov    edi,0x28
    0x21e87bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e87c1: mov    rbx,rax
    0x21e87c4: xorps  xmm0,xmm0
    0x21e87c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e87cb: movaps XMMWORD PTR [rbx],xmm0
    0x21e87ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21e87d6: mov    rdi,rbx
    0x21e87d9: call   1efeb80 <GameCore::Definition::AiEvent::AiEvent()@plt>
    0x21e87de: mov    rax,QWORD PTR [r14]
    0x21e87e1: xor    esi,esi
    0x21e87e3: mov    rdi,r14
    0x21e87e6: call   QWORD PTR [rax+0xf8]
    0x21e87ec: mov    rdi,rbx
    0x21e87ef: mov    esi,eax
    0x21e87f1: call   1f36a30 <GameCore::Definition::AiEvent::SetDatabaseRowId(int)@plt>
    0x21e87f6: mov    rax,QWORD PTR [r14]
    0x21e87f9: mov    esi,0x1
    0x21e87fe: mov    rdi,r14
    0x21e8801: call   QWORD PTR [rax+0xe8]
    0x21e8807: mov    rdi,rbx
    0x21e880a: mov    rsi,rax
    0x21e880d: call   1f71910 <GameCore::Definition::AiEvent::SetEventType(char const*)@plt>
    0x21e8812: mov    rax,rbx
    0x21e8815: add    rsp,0x8
    0x21e8819: pop    rbx
    0x21e881a: pop    r14
    0x21e881c: ret
    0x21e881d: mov    r14,rax
    0x21e8820: mov    rdi,rbx
    0x21e8823: call   1e79f60 <operator delete(void*)@plt>
    0x21e8828: mov    rdi,r14
    0x21e882b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e87b0";
}
// XP2 pending 0x21e8830
const char * GameCore::Definition::AiEventCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8830: lea    rax,[rip+0xc4d984]        # 2e361bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x59b>
    0x21e8837: ret
    */
    throw "TODO: reconstruct 0x21e8830";
}
// XP2 pending 0x21e8840
const char * GameCore::Definition::AiEventCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8840: lea    rax,[rip+0xc4d992]        # 2e361d9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5b9>
    0x21e8847: ret
    */
    throw "TODO: reconstruct 0x21e8840";
}
#endif // XP2 scaffold
