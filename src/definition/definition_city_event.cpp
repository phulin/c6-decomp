
#if 0 // XP2 scaffold
// GameCore::Definition::CityEvent
// XP2 pending 0x2228420
GameCore::Definition::CityEvent::CityEvent() {
    /* XP2 assembly
    0x2228420: push   r14
    0x2228422: push   rbx
    0x2228423: push   rax
    0x2228424: mov    rbx,rdi
    0x2228427: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222842c: mov    rax,QWORD PTR [rip+0x18e6385]        # 3b0e7b8 <vtable for GameCore::Definition::CityEvent+0xea890>
    0x2228433: add    rax,0x10
    0x2228437: mov    QWORD PTR [rbx],rax
    0x222843a: lea    rdi,[rbx+0x20]
    0x222843e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2228443: add    rsp,0x8
    0x2228447: pop    rbx
    0x2228448: pop    r14
    0x222844a: ret
    0x222844b: mov    r14,rax
    0x222844e: mov    rdi,rbx
    0x2228451: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2228456: mov    rdi,r14
    0x2228459: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228420";
}
// XP2 pending 0x22798c0
GameCore::Definition::CityEvent::~CityEvent() {
    /* XP2 assembly
    0x22798c0: push   rbx
    0x22798c1: mov    rbx,rdi
    0x22798c4: mov    rax,QWORD PTR [rip+0x1894eed]        # 3b0e7b8 <vtable for GameCore::Definition::CityEvent+0xea890>
    0x22798cb: add    rax,0x10
    0x22798cf: mov    QWORD PTR [rbx],rax
    0x22798d2: lea    rdi,[rbx+0x20]
    0x22798d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22798db: mov    rdi,rbx
    0x22798de: pop    rbx
    0x22798df: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22798c0";
}
// XP2 pending 0x22798f0
GameCore::Definition::CityEvent::~CityEvent() {
    /* XP2 assembly
    0x22798f0: push   rbx
    0x22798f1: mov    rbx,rdi
    0x22798f4: call   1f624e0 <GameCore::Definition::CityEvent::~CityEvent()@plt>
    0x22798f9: mov    rdi,rbx
    0x22798fc: pop    rbx
    0x22798fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22798f0";
}
// XP2 pending 0x210e160
int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e160: mov    eax,DWORD PTR [rdi+0x10]
    0x210e163: ret
    */
    throw "TODO: reconstruct 0x210e160";
}
// XP2 pending 0x2228460
void GameCore::Definition::CityEvent::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2228460: mov    DWORD PTR [rdi+0x10],esi
    0x2228463: ret
    */
    throw "TODO: reconstruct 0x2228460";
}
// XP2 pending 0x210e150
uint32 GameCore::Definition::CityEvent::GetCollectionIndex() const {
    /* XP2 assembly
    0x210e150: mov    eax,DWORD PTR [rdi+0x14]
    0x210e153: ret
    */
    throw "TODO: reconstruct 0x210e150";
}
// XP2 pending 0x22b53a0
void GameCore::Definition::CityEvent::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b53a0: mov    DWORD PTR [rdi+0x14],esi
    0x22b53a3: ret
    */
    throw "TODO: reconstruct 0x22b53a0";
}
// XP2 pending 0x22b58c0
uint32 GameCore::Definition::CityEvent::GetTypeHash() const {
    /* XP2 assembly
    0x22b58c0: mov    eax,DWORD PTR [rdi+0x18]
    0x22b58c3: ret
    */
    throw "TODO: reconstruct 0x22b58c0";
}
// XP2 pending 0x231b230
const char * GameCore::Definition::CityEvent::GetTypeName() const {
    /* XP2 assembly
    0x231b230: add    rdi,0x20
    0x231b234: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b230";
}
// XP2 pending 0x21eed40
void GameCore::Definition::CityEvent::SetEventType(const char * eventType) {
    /* XP2 assembly
    0x21eed40: push   r14
    0x21eed42: push   rbx
    0x21eed43: push   rax
    0x21eed44: mov    rbx,rsi
    0x21eed47: mov    r14,rdi
    0x21eed4a: lea    rdi,[r14+0x20]
    0x21eed4e: test   rbx,rbx
    0x21eed51: je     21eed65
    0x21eed53: mov    rsi,rbx
    0x21eed56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eed5b: mov    rdi,rbx
    0x21eed5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eed63: jmp    21eed6c
    0x21eed65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eed6a: xor    eax,eax
    0x21eed6c: mov    DWORD PTR [r14+0x18],eax
    0x21eed70: add    rsp,0x8
    0x21eed74: pop    rbx
    0x21eed75: pop    r14
    0x21eed77: ret
    */
    throw "TODO: reconstruct 0x21eed40";
}
// XP2 pending 0x231b200
void GameCore::Definition::CityEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b200: push   r14
    0x231b202: push   rbx
    0x231b203: push   rax
    0x231b204: mov    r14,rsi
    0x231b207: mov    rbx,rdi
    0x231b20a: call   1e8b0c0 <GameCore::Definition::CityEvent::GetTypeName() const@plt>
    0x231b20f: mov    rdi,rbx
    0x231b212: mov    rsi,r14
    0x231b215: mov    rdx,rax
    0x231b218: add    rsp,0x8
    0x231b21c: pop    rbx
    0x231b21d: pop    r14
    0x231b21f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CityEventCollectionBuilder
// XP2 pending 0x21eed80
GameCore::Definition::CityEvent * GameCore::Definition::CityEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eed80: push   r14
    0x21eed82: push   rbx
    0x21eed83: push   rax
    0x21eed84: mov    r14,rdi
    0x21eed87: mov    edi,0x28
    0x21eed8c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eed91: mov    rbx,rax
    0x21eed94: xorps  xmm0,xmm0
    0x21eed97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eed9b: movaps XMMWORD PTR [rbx],xmm0
    0x21eed9e: mov    QWORD PTR [rbx+0x20],0x0
    0x21eeda6: mov    rdi,rbx
    0x21eeda9: call   1f085d0 <GameCore::Definition::CityEvent::CityEvent()@plt>
    0x21eedae: mov    rax,QWORD PTR [r14]
    0x21eedb1: xor    esi,esi
    0x21eedb3: mov    rdi,r14
    0x21eedb6: call   QWORD PTR [rax+0xf8]
    0x21eedbc: mov    rdi,rbx
    0x21eedbf: mov    esi,eax
    0x21eedc1: call   1e9b5e0 <GameCore::Definition::CityEvent::SetDatabaseRowId(int)@plt>
    0x21eedc6: mov    rax,QWORD PTR [r14]
    0x21eedc9: mov    esi,0x1
    0x21eedce: mov    rdi,r14
    0x21eedd1: call   QWORD PTR [rax+0xe8]
    0x21eedd7: mov    rdi,rbx
    0x21eedda: mov    rsi,rax
    0x21eeddd: call   1f0e560 <GameCore::Definition::CityEvent::SetEventType(char const*)@plt>
    0x21eede2: mov    rax,rbx
    0x21eede5: add    rsp,0x8
    0x21eede9: pop    rbx
    0x21eedea: pop    r14
    0x21eedec: ret
    0x21eeded: mov    r14,rax
    0x21eedf0: mov    rdi,rbx
    0x21eedf3: call   1e79f60 <operator delete(void*)@plt>
    0x21eedf8: mov    rdi,r14
    0x21eedfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eed80";
}
// XP2 pending 0x21eee00
const char * GameCore::Definition::CityEventCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eee00: lea    rax,[rip+0xc48f93]        # 2e37d9a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x217a>
    0x21eee07: ret
    */
    throw "TODO: reconstruct 0x21eee00";
}
// XP2 pending 0x21eee10
const char * GameCore::Definition::CityEventCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eee10: lea    rax,[rip+0xc48fa3]        # 2e37dba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x219a>
    0x21eee17: ret
    */
    throw "TODO: reconstruct 0x21eee10";
}
#endif // XP2 scaffold
