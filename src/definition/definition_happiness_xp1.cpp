
#if 0 // XP2 scaffold
// GameCore::Definition::Happiness_XP1
// XP2 pending 0x22398c0
GameCore::Definition::Happiness_XP1::Happiness_XP1() {
    /* XP2 assembly
    0x22398c0: push   r14
    0x22398c2: push   rbx
    0x22398c3: push   rax
    0x22398c4: mov    rbx,rdi
    0x22398c7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22398cc: mov    rax,QWORD PTR [rip+0x18dde6d]        # 3b17740 <vtable for GameCore::Definition::Happiness_XP1+0xf1e58>
    0x22398d3: add    rax,0x10
    0x22398d7: mov    QWORD PTR [rbx],rax
    0x22398da: lea    rdi,[rbx+0x20]
    0x22398de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22398e3: add    rsp,0x8
    0x22398e7: pop    rbx
    0x22398e8: pop    r14
    0x22398ea: ret
    0x22398eb: mov    r14,rax
    0x22398ee: mov    rdi,rbx
    0x22398f1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22398f6: mov    rdi,r14
    0x22398f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22398c0";
}
// XP2 pending 0x227d150
GameCore::Definition::Happiness_XP1::~Happiness_XP1() {
    /* XP2 assembly
    0x227d150: push   rbx
    0x227d151: mov    rbx,rdi
    0x227d154: mov    rax,QWORD PTR [rip+0x189a5e5]        # 3b17740 <vtable for GameCore::Definition::Happiness_XP1+0xf1e58>
    0x227d15b: add    rax,0x10
    0x227d15f: mov    QWORD PTR [rbx],rax
    0x227d162: lea    rdi,[rbx+0x20]
    0x227d166: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d16b: mov    rdi,rbx
    0x227d16e: pop    rbx
    0x227d16f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d150";
}
// XP2 pending 0x227d180
GameCore::Definition::Happiness_XP1::~Happiness_XP1() {
    /* XP2 assembly
    0x227d180: push   rbx
    0x227d181: mov    rbx,rdi
    0x227d184: call   1f040c0 <GameCore::Definition::Happiness_XP1::~Happiness_XP1()@plt>
    0x227d189: mov    rdi,rbx
    0x227d18c: pop    rbx
    0x227d18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d180";
}
// XP2 pending 0x2239900
void GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239900: mov    DWORD PTR [rdi+0x10],esi
    0x2239903: ret
    */
    throw "TODO: reconstruct 0x2239900";
}
// XP2 pending 0x22dc240
void GameCore::Definition::Happiness_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dc240: mov    DWORD PTR [rdi+0x14],esi
    0x22dc243: ret
    */
    throw "TODO: reconstruct 0x22dc240";
}
// XP2 pending 0x231c9d0
const char * GameCore::Definition::Happiness_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231c9d0: add    rdi,0x20
    0x231c9d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c9d0";
}
// XP2 pending 0x21fe680
void GameCore::Definition::Happiness_XP1::SetHappinessType(const char * happinessType) {
    /* XP2 assembly
    0x21fe680: push   r14
    0x21fe682: push   rbx
    0x21fe683: push   rax
    0x21fe684: mov    rbx,rsi
    0x21fe687: mov    r14,rdi
    0x21fe68a: lea    rdi,[r14+0x20]
    0x21fe68e: test   rbx,rbx
    0x21fe691: je     21fe6a5
    0x21fe693: mov    rsi,rbx
    0x21fe696: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe69b: mov    rdi,rbx
    0x21fe69e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe6a3: jmp    21fe6ac
    0x21fe6a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe6aa: xor    eax,eax
    0x21fe6ac: mov    DWORD PTR [r14+0x18],eax
    0x21fe6b0: add    rsp,0x8
    0x21fe6b4: pop    rbx
    0x21fe6b5: pop    r14
    0x21fe6b7: ret
    */
    throw "TODO: reconstruct 0x21fe680";
}
// XP2 pending 0x2239910
void GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int32 identityPerTurnChange) {
    /* XP2 assembly
    0x2239910: mov    DWORD PTR [rdi+0x1c],esi
    0x2239913: ret
    */
    throw "TODO: reconstruct 0x2239910";
}
// XP2 pending 0x231c9a0
void GameCore::Definition::Happiness_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c9a0: push   r14
    0x231c9a2: push   rbx
    0x231c9a3: push   rax
    0x231c9a4: mov    r14,rsi
    0x231c9a7: mov    rbx,rdi
    0x231c9aa: call   1eef080 <GameCore::Definition::Happiness_XP1::GetTypeName() const@plt>
    0x231c9af: mov    rdi,rbx
    0x231c9b2: mov    rsi,r14
    0x231c9b5: mov    rdx,rax
    0x231c9b8: add    rsp,0x8
    0x231c9bc: pop    rbx
    0x231c9bd: pop    r14
    0x231c9bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Happiness_XP1CollectionBuilder
// XP2 pending 0x21fe6c0
GameCore::Definition::Happiness_XP1 * GameCore::Definition::Happiness_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe6c0: push   r14
    0x21fe6c2: push   rbx
    0x21fe6c3: push   rax
    0x21fe6c4: mov    r14,rdi
    0x21fe6c7: mov    edi,0x28
    0x21fe6cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe6d1: mov    rbx,rax
    0x21fe6d4: xorps  xmm0,xmm0
    0x21fe6d7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe6db: movaps XMMWORD PTR [rbx],xmm0
    0x21fe6de: mov    QWORD PTR [rbx+0x20],0x0
    0x21fe6e6: mov    rdi,rbx
    0x21fe6e9: call   1f92760 <GameCore::Definition::Happiness_XP1::Happiness_XP1()@plt>
    0x21fe6ee: mov    rax,QWORD PTR [r14]
    0x21fe6f1: xor    esi,esi
    0x21fe6f3: mov    rdi,r14
    0x21fe6f6: call   QWORD PTR [rax+0xf8]
    0x21fe6fc: mov    rdi,rbx
    0x21fe6ff: mov    esi,eax
    0x21fe701: call   1e1a6b0 <GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int)@plt>
    0x21fe706: mov    rax,QWORD PTR [r14]
    0x21fe709: mov    esi,0x1
    0x21fe70e: mov    rdi,r14
    0x21fe711: call   QWORD PTR [rax+0xe8]
    0x21fe717: mov    rdi,rbx
    0x21fe71a: mov    rsi,rax
    0x21fe71d: call   1e45550 <GameCore::Definition::Happiness_XP1::SetHappinessType(char const*)@plt>
    0x21fe722: mov    rax,QWORD PTR [r14]
    0x21fe725: mov    esi,0x2
    0x21fe72a: mov    rdi,r14
    0x21fe72d: call   QWORD PTR [rax+0xf8]
    0x21fe733: mov    rdi,rbx
    0x21fe736: mov    esi,eax
    0x21fe738: call   1ea4450 <GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int)@plt>
    0x21fe73d: mov    rax,rbx
    0x21fe740: add    rsp,0x8
    0x21fe744: pop    rbx
    0x21fe745: pop    r14
    0x21fe747: ret
    0x21fe748: mov    r14,rax
    0x21fe74b: mov    rdi,rbx
    0x21fe74e: call   1e79f60 <operator delete(void*)@plt>
    0x21fe753: mov    rdi,r14
    0x21fe756: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe6c0";
}
// XP2 pending 0x21fe760
const char * GameCore::Definition::Happiness_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe760: lea    rax,[rip+0xc3e37f]        # 2e3cae6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ec6>
    0x21fe767: ret
    */
    throw "TODO: reconstruct 0x21fe760";
}
// XP2 pending 0x21fe770
const char * GameCore::Definition::Happiness_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe770: lea    rax,[rip+0xc3e394]        # 2e3cb0b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6eeb>
    0x21fe777: ret
    */
    throw "TODO: reconstruct 0x21fe770";
}
#endif // XP2 scaffold
