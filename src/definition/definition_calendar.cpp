
#if 0 // XP2 scaffold
// GameCore::Definition::Calendar
// XP2 pending 0x22283b0
GameCore::Definition::Calendar::Calendar() {
    /* XP2 assembly
    0x22283b0: push   r15
    0x22283b2: push   r14
    0x22283b4: push   rbx
    0x22283b5: mov    rbx,rdi
    0x22283b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22283bd: mov    rax,QWORD PTR [rip+0x18eb51c]        # 3b138e0 <vtable for GameCore::Definition::Calendar+0xef9f8>
    0x22283c4: add    rax,0x10
    0x22283c8: mov    QWORD PTR [rbx],rax
    0x22283cb: lea    r14,[rbx+0x20]
    0x22283cf: mov    rdi,r14
    0x22283d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22283d7: lea    rdi,[rbx+0x28]
    0x22283db: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22283e0: pop    rbx
    0x22283e1: pop    r14
    0x22283e3: pop    r15
    0x22283e5: ret
    0x22283e6: mov    r15,rax
    0x22283e9: mov    rdi,r14
    0x22283ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22283f1: jmp    22283f6
    0x22283f3: mov    r15,rax
    0x22283f6: mov    rdi,rbx
    0x22283f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22283fe: mov    rdi,r15
    0x2228401: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22283b0";
}
// XP2 pending 0x2279870
GameCore::Definition::Calendar::~Calendar() {
    /* XP2 assembly
    0x2279870: push   rbx
    0x2279871: mov    rbx,rdi
    0x2279874: mov    rax,QWORD PTR [rip+0x189a065]        # 3b138e0 <vtable for GameCore::Definition::Calendar+0xef9f8>
    0x227987b: add    rax,0x10
    0x227987f: mov    QWORD PTR [rbx],rax
    0x2279882: lea    rdi,[rbx+0x28]
    0x2279886: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227988b: lea    rdi,[rbx+0x20]
    0x227988f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279894: mov    rdi,rbx
    0x2279897: pop    rbx
    0x2279898: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279870";
}
// XP2 pending 0x22798a0
GameCore::Definition::Calendar::~Calendar() {
    /* XP2 assembly
    0x22798a0: push   rbx
    0x22798a1: mov    rbx,rdi
    0x22798a4: call   1ed8b10 <GameCore::Definition::Calendar::~Calendar()@plt>
    0x22798a9: mov    rdi,rbx
    0x22798ac: pop    rbx
    0x22798ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22798a0";
}
// XP2 pending 0x2228410
void GameCore::Definition::Calendar::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2228410: mov    DWORD PTR [rdi+0x10],esi
    0x2228413: ret
    */
    throw "TODO: reconstruct 0x2228410";
}
// XP2 pending 0x22b4b70
void GameCore::Definition::Calendar::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b4b70: mov    DWORD PTR [rdi+0x14],esi
    0x22b4b73: ret
    */
    throw "TODO: reconstruct 0x22b4b70";
}
// XP2 pending 0x22b50a0
uint32 GameCore::Definition::Calendar::GetTypeHash() const {
    /* XP2 assembly
    0x22b50a0: mov    eax,DWORD PTR [rdi+0x18]
    0x22b50a3: ret
    */
    throw "TODO: reconstruct 0x22b50a0";
}
// XP2 pending 0x231b1d0
const char * GameCore::Definition::Calendar::GetTypeName() const {
    /* XP2 assembly
    0x231b1d0: add    rdi,0x20
    0x231b1d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b1d0";
}
// XP2 pending 0x21eebc0
void GameCore::Definition::Calendar::SetCalendarType(const char * calendarType) {
    /* XP2 assembly
    0x21eebc0: push   r14
    0x21eebc2: push   rbx
    0x21eebc3: push   rax
    0x21eebc4: mov    rbx,rsi
    0x21eebc7: mov    r14,rdi
    0x21eebca: lea    rdi,[r14+0x20]
    0x21eebce: test   rbx,rbx
    0x21eebd1: je     21eebe5
    0x21eebd3: mov    rsi,rbx
    0x21eebd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eebdb: mov    rdi,rbx
    0x21eebde: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eebe3: jmp    21eebec
    0x21eebe5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eebea: xor    eax,eax
    0x21eebec: mov    DWORD PTR [r14+0x18],eax
    0x21eebf0: add    rsp,0x8
    0x21eebf4: pop    rbx
    0x21eebf5: pop    r14
    0x21eebf7: ret
    */
    throw "TODO: reconstruct 0x21eebc0";
}
// XP2 pending 0x21eec00
void GameCore::Definition::Calendar::SetDescription(const char * description) {
    /* XP2 assembly
    0x21eec00: push   r14
    0x21eec02: push   rbx
    0x21eec03: push   rax
    0x21eec04: mov    rbx,rdi
    0x21eec07: test   rsi,rsi
    0x21eec0a: je     21eec36
    0x21eec0c: mov    r14,rsp
    0x21eec0f: mov    rdi,r14
    0x21eec12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eec17: add    rbx,0x28
    0x21eec1b: mov    rdi,rbx
    0x21eec1e: mov    rsi,r14
    0x21eec21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eec26: mov    rdi,rsp
    0x21eec29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eec2e: add    rsp,0x8
    0x21eec32: pop    rbx
    0x21eec33: pop    r14
    0x21eec35: ret
    0x21eec36: add    rbx,0x28
    0x21eec3a: mov    rdi,rbx
    0x21eec3d: add    rsp,0x8
    0x21eec41: pop    rbx
    0x21eec42: pop    r14
    0x21eec44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eec49: mov    rbx,rax
    0x21eec4c: mov    rdi,rsp
    0x21eec4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eec54: mov    rdi,rbx
    0x21eec57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eec00";
}
// XP2 pending 0x231b1a0
void GameCore::Definition::Calendar::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b1a0: push   r14
    0x231b1a2: push   rbx
    0x231b1a3: push   rax
    0x231b1a4: mov    r14,rsi
    0x231b1a7: mov    rbx,rdi
    0x231b1aa: call   1eccd50 <GameCore::Definition::Calendar::GetTypeName() const@plt>
    0x231b1af: mov    rdi,rbx
    0x231b1b2: mov    rsi,r14
    0x231b1b5: mov    rdx,rax
    0x231b1b8: add    rsp,0x8
    0x231b1bc: pop    rbx
    0x231b1bd: pop    r14
    0x231b1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CalendarCollectionBuilder
// XP2 pending 0x21eec60
GameCore::Definition::Calendar * GameCore::Definition::CalendarCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eec60: push   r14
    0x21eec62: push   rbx
    0x21eec63: push   rax
    0x21eec64: mov    r14,rdi
    0x21eec67: mov    edi,0x38
    0x21eec6c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eec71: mov    rbx,rax
    0x21eec74: xorps  xmm0,xmm0
    0x21eec77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eec7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eec7f: movaps XMMWORD PTR [rbx],xmm0
    0x21eec82: mov    QWORD PTR [rbx+0x30],0x0
    0x21eec8a: mov    rdi,rbx
    0x21eec8d: call   1eb5970 <GameCore::Definition::Calendar::Calendar()@plt>
    0x21eec92: mov    rax,QWORD PTR [r14]
    0x21eec95: xor    esi,esi
    0x21eec97: mov    rdi,r14
    0x21eec9a: call   QWORD PTR [rax+0xf8]
    0x21eeca0: mov    rdi,rbx
    0x21eeca3: mov    esi,eax
    0x21eeca5: call   1e0ad70 <GameCore::Definition::Calendar::SetDatabaseRowId(int)@plt>
    0x21eecaa: mov    rax,QWORD PTR [r14]
    0x21eecad: mov    esi,0x1
    0x21eecb2: mov    rdi,r14
    0x21eecb5: call   QWORD PTR [rax+0xe8]
    0x21eecbb: mov    rdi,rbx
    0x21eecbe: mov    rsi,rax
    0x21eecc1: call   1ee83c0 <GameCore::Definition::Calendar::SetCalendarType(char const*)@plt>
    0x21eecc6: mov    rax,QWORD PTR [r14]
    0x21eecc9: mov    esi,0x2
    0x21eecce: mov    rdi,r14
    0x21eecd1: call   QWORD PTR [rax+0xd0]
    0x21eecd7: cmp    eax,0x5
    0x21eecda: jne    21eece3
    0x21eecdc: xor    esi,esi
    0x21eecde: mov    rdi,rbx
    0x21eece1: jmp    21eecfa
    0x21eece3: mov    rax,QWORD PTR [r14]
    0x21eece6: mov    esi,0x2
    0x21eeceb: mov    rdi,r14
    0x21eecee: call   QWORD PTR [rax+0xe8]
    0x21eecf4: mov    rdi,rbx
    0x21eecf7: mov    rsi,rax
    0x21eecfa: call   1ef8e40 <GameCore::Definition::Calendar::SetDescription(char const*)@plt>
    0x21eecff: mov    rax,rbx
    0x21eed02: add    rsp,0x8
    0x21eed06: pop    rbx
    0x21eed07: pop    r14
    0x21eed09: ret
    0x21eed0a: mov    r14,rax
    0x21eed0d: mov    rdi,rbx
    0x21eed10: call   1e79f60 <operator delete(void*)@plt>
    0x21eed15: mov    rdi,r14
    0x21eed18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eec60";
}
// XP2 pending 0x21eed20
const char * GameCore::Definition::CalendarCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eed20: lea    rax,[rip+0xc4900e]        # 2e37d35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2115>
    0x21eed27: ret
    */
    throw "TODO: reconstruct 0x21eed20";
}
// XP2 pending 0x21eed30
const char * GameCore::Definition::CalendarCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eed30: lea    rax,[rip+0xc4901d]        # 2e37d54 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2134>
    0x21eed37: ret
    */
    throw "TODO: reconstruct 0x21eed30";
}
#endif // XP2 scaffold
