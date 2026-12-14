
#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationModifiers
// XP2 pending 0x222a920
GameCore::Definition::CommemorationModifiers::CommemorationModifiers() {
    /* XP2 assembly
    0x222a920: push   r15
    0x222a922: push   r14
    0x222a924: push   rbx
    0x222a925: mov    rbx,rdi
    0x222a928: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a92d: mov    rax,QWORD PTR [rip+0x18ef5b4]        # 3b19ee8 <vtable for GameCore::Definition::CommemorationModifiers+0xf5cc0>
    0x222a934: add    rax,0x10
    0x222a938: mov    QWORD PTR [rbx],rax
    0x222a93b: lea    r14,[rbx+0x18]
    0x222a93f: mov    rdi,r14
    0x222a942: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a947: lea    rdi,[rbx+0x20]
    0x222a94b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a950: pop    rbx
    0x222a951: pop    r14
    0x222a953: pop    r15
    0x222a955: ret
    0x222a956: mov    r15,rax
    0x222a959: mov    rdi,r14
    0x222a95c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a961: jmp    222a966
    0x222a963: mov    r15,rax
    0x222a966: mov    rdi,rbx
    0x222a969: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a96e: mov    rdi,r15
    0x222a971: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a920";
}
// XP2 pending 0x227a1b0
GameCore::Definition::CommemorationModifiers::~CommemorationModifiers() {
    /* XP2 assembly
    0x227a1b0: push   rbx
    0x227a1b1: mov    rbx,rdi
    0x227a1b4: mov    rax,QWORD PTR [rip+0x189fd2d]        # 3b19ee8 <vtable for GameCore::Definition::CommemorationModifiers+0xf5cc0>
    0x227a1bb: add    rax,0x10
    0x227a1bf: mov    QWORD PTR [rbx],rax
    0x227a1c2: lea    rdi,[rbx+0x20]
    0x227a1c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a1cb: lea    rdi,[rbx+0x18]
    0x227a1cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a1d4: mov    rdi,rbx
    0x227a1d7: pop    rbx
    0x227a1d8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a1b0";
}
// XP2 pending 0x227a1e0
GameCore::Definition::CommemorationModifiers::~CommemorationModifiers() {
    /* XP2 assembly
    0x227a1e0: push   rbx
    0x227a1e1: mov    rbx,rdi
    0x227a1e4: call   1f05920 <GameCore::Definition::CommemorationModifiers::~CommemorationModifiers()@plt>
    0x227a1e9: mov    rdi,rbx
    0x227a1ec: pop    rbx
    0x227a1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a1e0";
}
// XP2 pending 0x228b420
int32 GameCore::Definition::CommemorationModifiers::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b420: mov    eax,DWORD PTR [rdi+0x10]
    0x228b423: ret
    */
    throw "TODO: reconstruct 0x228b420";
}
// XP2 pending 0x222a980
void GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222a980: mov    DWORD PTR [rdi+0x10],esi
    0x222a983: ret
    */
    throw "TODO: reconstruct 0x222a980";
}
// XP2 pending 0x22b9650
void GameCore::Definition::CommemorationModifiers::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b9650: mov    DWORD PTR [rdi+0x14],esi
    0x22b9653: ret
    */
    throw "TODO: reconstruct 0x22b9650";
}
// XP2 pending 0x21f0490
void GameCore::Definition::CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0490: add    rdi,0x18
    0x21f0494: test   rsi,rsi
    0x21f0497: je     21f049e
    0x21f0499: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f049e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f0490";
}
// XP2 pending 0x21f04b0
void GameCore::Definition::CommemorationModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f04b0: add    rdi,0x20
    0x21f04b4: test   rsi,rsi
    0x21f04b7: je     21f04be
    0x21f04b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f04be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f04b0";
}
// XP2 pending 0x231b4c0
void GameCore::Definition::CommemorationModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b4c0: ret
    */
    throw "TODO: reconstruct 0x231b4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationModifiersCollectionBuilder
// XP2 pending 0x21f04d0
GameCore::Definition::CommemorationModifiers * GameCore::Definition::CommemorationModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f04d0: push   r14
    0x21f04d2: push   rbx
    0x21f04d3: push   rax
    0x21f04d4: mov    r14,rdi
    0x21f04d7: mov    edi,0x28
    0x21f04dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f04e1: mov    rbx,rax
    0x21f04e4: xorps  xmm0,xmm0
    0x21f04e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f04eb: movaps XMMWORD PTR [rbx],xmm0
    0x21f04ee: mov    QWORD PTR [rbx+0x20],0x0
    0x21f04f6: mov    rdi,rbx
    0x21f04f9: call   1e69180 <GameCore::Definition::CommemorationModifiers::CommemorationModifiers()@plt>
    0x21f04fe: mov    rax,QWORD PTR [r14]
    0x21f0501: xor    esi,esi
    0x21f0503: mov    rdi,r14
    0x21f0506: call   QWORD PTR [rax+0xf8]
    0x21f050c: mov    rdi,rbx
    0x21f050f: mov    esi,eax
    0x21f0511: call   1fad450 <GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int)@plt>
    0x21f0516: mov    rax,QWORD PTR [r14]
    0x21f0519: mov    esi,0x1
    0x21f051e: mov    rdi,r14
    0x21f0521: call   QWORD PTR [rax+0xe8]
    0x21f0527: mov    rdi,rbx
    0x21f052a: mov    rsi,rax
    0x21f052d: call   1ec73a0 <GameCore::Definition::CommemorationModifiers::SetCommemorationType(char const*)@plt>
    0x21f0532: mov    rax,QWORD PTR [r14]
    0x21f0535: mov    esi,0x2
    0x21f053a: mov    rdi,r14
    0x21f053d: call   QWORD PTR [rax+0xe8]
    0x21f0543: mov    rdi,rbx
    0x21f0546: mov    rsi,rax
    0x21f0549: call   1eebe00 <GameCore::Definition::CommemorationModifiers::SetModifierId(char const*)@plt>
    0x21f054e: mov    rax,rbx
    0x21f0551: add    rsp,0x8
    0x21f0555: pop    rbx
    0x21f0556: pop    r14
    0x21f0558: ret
    0x21f0559: mov    r14,rax
    0x21f055c: mov    rdi,rbx
    0x21f055f: call   1e79f60 <operator delete(void*)@plt>
    0x21f0564: mov    rdi,r14
    0x21f0567: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f04d0";
}
// XP2 pending 0x21f0570
const char * GameCore::Definition::CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0570: lea    rax,[rip+0xc47f70]        # 2e384e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x28c7>
    0x21f0577: ret
    */
    throw "TODO: reconstruct 0x21f0570";
}
// XP2 pending 0x21f0580
const char * GameCore::Definition::CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0580: lea    rax,[rip+0xc47f8c]        # 2e38513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x28f3>
    0x21f0587: ret
    */
    throw "TODO: reconstruct 0x21f0580";
}
#endif // XP2 scaffold
