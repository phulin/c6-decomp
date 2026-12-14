
#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgenda
// XP2 pending 0x2233400
GameCore::Definition::ExclusiveAgenda::ExclusiveAgenda() {
    /* XP2 assembly
    0x2233400: push   r15
    0x2233402: push   r14
    0x2233404: push   rbx
    0x2233405: mov    rbx,rdi
    0x2233408: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223340d: mov    rax,QWORD PTR [rip+0x18dd2f4]        # 3b10708 <vtable for GameCore::Definition::ExclusiveAgenda+0xeb960>
    0x2233414: add    rax,0x10
    0x2233418: mov    QWORD PTR [rbx],rax
    0x223341b: lea    r14,[rbx+0x18]
    0x223341f: mov    rdi,r14
    0x2233422: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233427: lea    rdi,[rbx+0x20]
    0x223342b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233430: pop    rbx
    0x2233431: pop    r14
    0x2233433: pop    r15
    0x2233435: ret
    0x2233436: mov    r15,rax
    0x2233439: mov    rdi,r14
    0x223343c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233441: jmp    2233446
    0x2233443: mov    r15,rax
    0x2233446: mov    rdi,rbx
    0x2233449: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223344e: mov    rdi,r15
    0x2233451: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233400";
}
// XP2 pending 0x227bbf0
GameCore::Definition::ExclusiveAgenda::~ExclusiveAgenda() {
    /* XP2 assembly
    0x227bbf0: push   rbx
    0x227bbf1: mov    rbx,rdi
    0x227bbf4: mov    rax,QWORD PTR [rip+0x1894b0d]        # 3b10708 <vtable for GameCore::Definition::ExclusiveAgenda+0xeb960>
    0x227bbfb: add    rax,0x10
    0x227bbff: mov    QWORD PTR [rbx],rax
    0x227bc02: lea    rdi,[rbx+0x20]
    0x227bc06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bc0b: lea    rdi,[rbx+0x18]
    0x227bc0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bc14: mov    rdi,rbx
    0x227bc17: pop    rbx
    0x227bc18: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bbf0";
}
// XP2 pending 0x227bc20
GameCore::Definition::ExclusiveAgenda::~ExclusiveAgenda() {
    /* XP2 assembly
    0x227bc20: push   rbx
    0x227bc21: mov    rbx,rdi
    0x227bc24: call   1e12bb0 <GameCore::Definition::ExclusiveAgenda::~ExclusiveAgenda()@plt>
    0x227bc29: mov    rdi,rbx
    0x227bc2c: pop    rbx
    0x227bc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bc20";
}
// XP2 pending 0x2292930
int32 GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292930: mov    eax,DWORD PTR [rdi+0x10]
    0x2292933: ret
    */
    throw "TODO: reconstruct 0x2292930";
}
// XP2 pending 0x2233460
void GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2233460: mov    DWORD PTR [rdi+0x10],esi
    0x2233463: ret
    */
    throw "TODO: reconstruct 0x2233460";
}
// XP2 pending 0x22ca5e0
void GameCore::Definition::ExclusiveAgenda::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ca5e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca5e3: ret
    */
    throw "TODO: reconstruct 0x22ca5e0";
}
// XP2 pending 0x21f8620
void GameCore::Definition::ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    /* XP2 assembly
    0x21f8620: add    rdi,0x18
    0x21f8624: test   rsi,rsi
    0x21f8627: je     21f862e
    0x21f8629: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f862e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8620";
}
// XP2 pending 0x21f8640
void GameCore::Definition::ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    /* XP2 assembly
    0x21f8640: add    rdi,0x20
    0x21f8644: test   rsi,rsi
    0x21f8647: je     21f864e
    0x21f8649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f864e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8640";
}
// XP2 pending 0x2292950
void GameCore::Definition::ExclusiveAgenda::SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference) {
    /* XP2 assembly
    0x2292950: mov    QWORD PTR [rdi+0x28],rsi
    0x2292954: ret
    */
    throw "TODO: reconstruct 0x2292950";
}
// XP2 pending 0x2292980
void GameCore::Definition::ExclusiveAgenda::SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference) {
    /* XP2 assembly
    0x2292980: mov    QWORD PTR [rdi+0x30],rsi
    0x2292984: ret
    */
    throw "TODO: reconstruct 0x2292980";
}
// XP2 pending 0x231bec0
void GameCore::Definition::ExclusiveAgenda::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bec0: ret
    */
    throw "TODO: reconstruct 0x231bec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder
// XP2 pending 0x2292900
const char * GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292900: lea    rax,[rip+0xbb976f]        # 2e4c076 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16456>
    0x2292907: ret
    */
    throw "TODO: reconstruct 0x2292900";
}
// XP2 pending 0x2292940
void GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference) {
    /* XP2 assembly
    0x2292940: jmp    1f227f0 <GameCore::Definition::ExclusiveAgenda::SetAgendaOneReference(GameCore::Definition::Agenda const*)@plt>
    */
    throw "TODO: reconstruct 0x2292940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder
// XP2 pending 0x2292960
const char * GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292960: lea    rax,[rip+0xbb97a5]        # 2e4c10c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x164ec>
    0x2292967: ret
    */
    throw "TODO: reconstruct 0x2292960";
}
// XP2 pending 0x2292970
void GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference) {
    /* XP2 assembly
    0x2292970: jmp    1e74340 <GameCore::Definition::ExclusiveAgenda::SetAgendaTwoReference(GameCore::Definition::Agenda const*)@plt>
    */
    throw "TODO: reconstruct 0x2292970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaCollectionBuilder
// XP2 pending 0x21f8660
GameCore::Definition::ExclusiveAgenda * GameCore::Definition::ExclusiveAgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8660: push   r14
    0x21f8662: push   rbx
    0x21f8663: push   rax
    0x21f8664: mov    r14,rdi
    0x21f8667: mov    edi,0x38
    0x21f866c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8671: mov    rbx,rax
    0x21f8674: xorps  xmm0,xmm0
    0x21f8677: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f867b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f867f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8682: mov    QWORD PTR [rbx+0x30],0x0
    0x21f868a: mov    rdi,rbx
    0x21f868d: call   1e084a0 <GameCore::Definition::ExclusiveAgenda::ExclusiveAgenda()@plt>
    0x21f8692: mov    rax,QWORD PTR [r14]
    0x21f8695: xor    esi,esi
    0x21f8697: mov    rdi,r14
    0x21f869a: call   QWORD PTR [rax+0xf8]
    0x21f86a0: mov    rdi,rbx
    0x21f86a3: mov    esi,eax
    0x21f86a5: call   1ec7cd0 <GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int)@plt>
    0x21f86aa: mov    rax,QWORD PTR [r14]
    0x21f86ad: mov    esi,0x1
    0x21f86b2: mov    rdi,r14
    0x21f86b5: call   QWORD PTR [rax+0xe8]
    0x21f86bb: mov    rdi,rbx
    0x21f86be: mov    rsi,rax
    0x21f86c1: call   1e41010 <GameCore::Definition::ExclusiveAgenda::SetAgendaOne(char const*)@plt>
    0x21f86c6: mov    rax,QWORD PTR [r14]
    0x21f86c9: mov    esi,0x2
    0x21f86ce: mov    rdi,r14
    0x21f86d1: call   QWORD PTR [rax+0xe8]
    0x21f86d7: mov    rdi,rbx
    0x21f86da: mov    rsi,rax
    0x21f86dd: call   1e7cb50 <GameCore::Definition::ExclusiveAgenda::SetAgendaTwo(char const*)@plt>
    0x21f86e2: mov    rax,rbx
    0x21f86e5: add    rsp,0x8
    0x21f86e9: pop    rbx
    0x21f86ea: pop    r14
    0x21f86ec: ret
    0x21f86ed: mov    r14,rax
    0x21f86f0: mov    rdi,rbx
    0x21f86f3: call   1e79f60 <operator delete(void*)@plt>
    0x21f86f8: mov    rdi,r14
    0x21f86fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8660";
}
// XP2 pending 0x21f8700
const char * GameCore::Definition::ExclusiveAgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f8700: lea    rax,[rip+0xc423be]        # 2e3aac5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4ea5>
    0x21f8707: ret
    */
    throw "TODO: reconstruct 0x21f8700";
}
// XP2 pending 0x21f8710
const char * GameCore::Definition::ExclusiveAgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8710: lea    rax,[rip+0xc423d4]        # 2e3aaeb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4ecb>
    0x21f8717: ret
    */
    throw "TODO: reconstruct 0x21f8710";
}
#endif // XP2 scaffold
