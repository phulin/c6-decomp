
#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTrait
// XP2 pending 0x2221130
GameCore::Definition::AgendaTrait::AgendaTrait() {
    /* XP2 assembly
    0x2221130: push   r15
    0x2221132: push   r14
    0x2221134: push   rbx
    0x2221135: mov    rbx,rdi
    0x2221138: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222113d: mov    rax,QWORD PTR [rip+0x18e5c94]        # 3b06dd8 <vtable for GameCore::Definition::AgendaTrait+0xe38f0>
    0x2221144: add    rax,0x10
    0x2221148: mov    QWORD PTR [rbx],rax
    0x222114b: lea    r14,[rbx+0x18]
    0x222114f: mov    rdi,r14
    0x2221152: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221157: lea    rdi,[rbx+0x20]
    0x222115b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221160: pop    rbx
    0x2221161: pop    r14
    0x2221163: pop    r15
    0x2221165: ret
    0x2221166: mov    r15,rax
    0x2221169: mov    rdi,r14
    0x222116c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221171: jmp    2221176
    0x2221173: mov    r15,rax
    0x2221176: mov    rdi,rbx
    0x2221179: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222117e: mov    rdi,r15
    0x2221181: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221130";
}
// XP2 pending 0x2278340
GameCore::Definition::AgendaTrait::~AgendaTrait() {
    /* XP2 assembly
    0x2278340: push   rbx
    0x2278341: mov    rbx,rdi
    0x2278344: mov    rax,QWORD PTR [rip+0x188ea8d]        # 3b06dd8 <vtable for GameCore::Definition::AgendaTrait+0xe38f0>
    0x227834b: add    rax,0x10
    0x227834f: mov    QWORD PTR [rbx],rax
    0x2278352: lea    rdi,[rbx+0x20]
    0x2278356: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227835b: lea    rdi,[rbx+0x18]
    0x227835f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278364: mov    rdi,rbx
    0x2278367: pop    rbx
    0x2278368: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278340";
}
// XP2 pending 0x2278370
GameCore::Definition::AgendaTrait::~AgendaTrait() {
    /* XP2 assembly
    0x2278370: push   rbx
    0x2278371: mov    rbx,rdi
    0x2278374: call   1f137e0 <GameCore::Definition::AgendaTrait::~AgendaTrait()@plt>
    0x2278379: mov    rdi,rbx
    0x227837c: pop    rbx
    0x227837d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278370";
}
// XP2 pending 0x2221190
void GameCore::Definition::AgendaTrait::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2221190: mov    DWORD PTR [rdi+0x10],esi
    0x2221193: ret
    */
    throw "TODO: reconstruct 0x2221190";
}
// XP2 pending 0x22a8150
void GameCore::Definition::AgendaTrait::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a8150: mov    DWORD PTR [rdi+0x14],esi
    0x22a8153: ret
    */
    throw "TODO: reconstruct 0x22a8150";
}
// XP2 pending 0x21e8410
void GameCore::Definition::AgendaTrait::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e8410: add    rdi,0x18
    0x21e8414: test   rsi,rsi
    0x21e8417: je     21e841e
    0x21e8419: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e841e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8410";
}
// XP2 pending 0x21e8430
void GameCore::Definition::AgendaTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21e8430: add    rdi,0x20
    0x21e8434: test   rsi,rsi
    0x21e8437: je     21e843e
    0x21e8439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e843e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8430";
}
// XP2 pending 0x231aa40
void GameCore::Definition::AgendaTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa40: ret
    */
    throw "TODO: reconstruct 0x231aa40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTraitCollectionBuilder
// XP2 pending 0x21e8450
GameCore::Definition::AgendaTrait * GameCore::Definition::AgendaTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8450: push   r14
    0x21e8452: push   rbx
    0x21e8453: push   rax
    0x21e8454: mov    r14,rdi
    0x21e8457: mov    edi,0x28
    0x21e845c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8461: mov    rbx,rax
    0x21e8464: xorps  xmm0,xmm0
    0x21e8467: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e846b: movaps XMMWORD PTR [rbx],xmm0
    0x21e846e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8476: mov    rdi,rbx
    0x21e8479: call   1e534c0 <GameCore::Definition::AgendaTrait::AgendaTrait()@plt>
    0x21e847e: mov    rax,QWORD PTR [r14]
    0x21e8481: xor    esi,esi
    0x21e8483: mov    rdi,r14
    0x21e8486: call   QWORD PTR [rax+0xf8]
    0x21e848c: mov    rdi,rbx
    0x21e848f: mov    esi,eax
    0x21e8491: call   1f46dc0 <GameCore::Definition::AgendaTrait::SetDatabaseRowId(int)@plt>
    0x21e8496: mov    rax,QWORD PTR [r14]
    0x21e8499: mov    esi,0x1
    0x21e849e: mov    rdi,r14
    0x21e84a1: call   QWORD PTR [rax+0xe8]
    0x21e84a7: mov    rdi,rbx
    0x21e84aa: mov    rsi,rax
    0x21e84ad: call   1e22850 <GameCore::Definition::AgendaTrait::SetAgendaType(char const*)@plt>
    0x21e84b2: mov    rax,QWORD PTR [r14]
    0x21e84b5: mov    esi,0x2
    0x21e84ba: mov    rdi,r14
    0x21e84bd: call   QWORD PTR [rax+0xe8]
    0x21e84c3: mov    rdi,rbx
    0x21e84c6: mov    rsi,rax
    0x21e84c9: call   1f05a80 <GameCore::Definition::AgendaTrait::SetTraitType(char const*)@plt>
    0x21e84ce: mov    rax,rbx
    0x21e84d1: add    rsp,0x8
    0x21e84d5: pop    rbx
    0x21e84d6: pop    r14
    0x21e84d8: ret
    0x21e84d9: mov    r14,rax
    0x21e84dc: mov    rdi,rbx
    0x21e84df: call   1e79f60 <operator delete(void*)@plt>
    0x21e84e4: mov    rdi,r14
    0x21e84e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8450";
}
// XP2 pending 0x21e84f0
const char * GameCore::Definition::AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e84f0: lea    rax,[rip+0xc4db65]        # 2e3605c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x43c>
    0x21e84f7: ret
    */
    throw "TODO: reconstruct 0x21e84f0";
}
// XP2 pending 0x21e8500
const char * GameCore::Definition::AgendaTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8500: lea    rax,[rip+0xc4db77]        # 2e3607e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x45e>
    0x21e8507: ret
    */
    throw "TODO: reconstruct 0x21e8500";
}
#endif // XP2 scaffold
