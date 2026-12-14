
#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkModifier
// XP2 pending 0x2238f20
GameCore::Definition::GreatWorkModifier::GreatWorkModifier() {
    /* XP2 assembly
    0x2238f20: push   r15
    0x2238f22: push   r14
    0x2238f24: push   rbx
    0x2238f25: mov    rbx,rdi
    0x2238f28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2238f2d: mov    rax,QWORD PTR [rip+0x18dfc4c]        # 3b18b80 <vtable for GameCore::Definition::GreatWorkModifier+0xf3498>
    0x2238f34: add    rax,0x10
    0x2238f38: mov    QWORD PTR [rbx],rax
    0x2238f3b: lea    r14,[rbx+0x18]
    0x2238f3f: mov    rdi,r14
    0x2238f42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238f47: lea    rdi,[rbx+0x20]
    0x2238f4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238f50: pop    rbx
    0x2238f51: pop    r14
    0x2238f53: pop    r15
    0x2238f55: ret
    0x2238f56: mov    r15,rax
    0x2238f59: mov    rdi,r14
    0x2238f5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2238f61: jmp    2238f66
    0x2238f63: mov    r15,rax
    0x2238f66: mov    rdi,rbx
    0x2238f69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2238f6e: mov    rdi,r15
    0x2238f71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238f20";
}
// XP2 pending 0x227ce80
GameCore::Definition::GreatWorkModifier::~GreatWorkModifier() {
    /* XP2 assembly
    0x227ce80: push   rbx
    0x227ce81: mov    rbx,rdi
    0x227ce84: mov    rax,QWORD PTR [rip+0x189bcf5]        # 3b18b80 <vtable for GameCore::Definition::GreatWorkModifier+0xf3498>
    0x227ce8b: add    rax,0x10
    0x227ce8f: mov    QWORD PTR [rbx],rax
    0x227ce92: lea    rdi,[rbx+0x20]
    0x227ce96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ce9b: lea    rdi,[rbx+0x18]
    0x227ce9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cea4: mov    rdi,rbx
    0x227cea7: pop    rbx
    0x227cea8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ce80";
}
// XP2 pending 0x227ceb0
GameCore::Definition::GreatWorkModifier::~GreatWorkModifier() {
    /* XP2 assembly
    0x227ceb0: push   rbx
    0x227ceb1: mov    rbx,rdi
    0x227ceb4: call   1f03d00 <GameCore::Definition::GreatWorkModifier::~GreatWorkModifier()@plt>
    0x227ceb9: mov    rdi,rbx
    0x227cebc: pop    rbx
    0x227cebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ceb0";
}
// XP2 pending 0x2238f80
void GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2238f80: mov    DWORD PTR [rdi+0x10],esi
    0x2238f83: ret
    */
    throw "TODO: reconstruct 0x2238f80";
}
// XP2 pending 0x22da6b0
void GameCore::Definition::GreatWorkModifier::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22da6b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da6b3: ret
    */
    throw "TODO: reconstruct 0x22da6b0";
}
// XP2 pending 0x21fd960
void GameCore::Definition::GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fd960: add    rdi,0x18
    0x21fd964: test   rsi,rsi
    0x21fd967: je     21fd96e
    0x21fd969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fd960";
}
// XP2 pending 0x21fd980
void GameCore::Definition::GreatWorkModifier::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21fd980: add    rdi,0x20
    0x21fd984: test   rsi,rsi
    0x21fd987: je     21fd98e
    0x21fd989: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd98e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fd980";
}
// XP2 pending 0x231c880
void GameCore::Definition::GreatWorkModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c880: ret
    */
    throw "TODO: reconstruct 0x231c880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkModifierCollectionBuilder
// XP2 pending 0x21fd9a0
GameCore::Definition::GreatWorkModifier * GameCore::Definition::GreatWorkModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fd9a0: push   r14
    0x21fd9a2: push   rbx
    0x21fd9a3: push   rax
    0x21fd9a4: mov    r14,rdi
    0x21fd9a7: mov    edi,0x28
    0x21fd9ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fd9b1: mov    rbx,rax
    0x21fd9b4: xorps  xmm0,xmm0
    0x21fd9b7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fd9bb: movaps XMMWORD PTR [rbx],xmm0
    0x21fd9be: mov    QWORD PTR [rbx+0x20],0x0
    0x21fd9c6: mov    rdi,rbx
    0x21fd9c9: call   1e3f330 <GameCore::Definition::GreatWorkModifier::GreatWorkModifier()@plt>
    0x21fd9ce: mov    rax,QWORD PTR [r14]
    0x21fd9d1: xor    esi,esi
    0x21fd9d3: mov    rdi,r14
    0x21fd9d6: call   QWORD PTR [rax+0xf8]
    0x21fd9dc: mov    rdi,rbx
    0x21fd9df: mov    esi,eax
    0x21fd9e1: call   1f15ed0 <GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int)@plt>
    0x21fd9e6: mov    rax,QWORD PTR [r14]
    0x21fd9e9: mov    esi,0x1
    0x21fd9ee: mov    rdi,r14
    0x21fd9f1: call   QWORD PTR [rax+0xe8]
    0x21fd9f7: mov    rdi,rbx
    0x21fd9fa: mov    rsi,rax
    0x21fd9fd: call   1e5a770 <GameCore::Definition::GreatWorkModifier::SetGreatWorkType(char const*)@plt>
    0x21fda02: mov    rax,QWORD PTR [r14]
    0x21fda05: mov    esi,0x2
    0x21fda0a: mov    rdi,r14
    0x21fda0d: call   QWORD PTR [rax+0xe8]
    0x21fda13: mov    rdi,rbx
    0x21fda16: mov    rsi,rax
    0x21fda19: call   1f82d50 <GameCore::Definition::GreatWorkModifier::SetModifierID(char const*)@plt>
    0x21fda1e: mov    rax,rbx
    0x21fda21: add    rsp,0x8
    0x21fda25: pop    rbx
    0x21fda26: pop    r14
    0x21fda28: ret
    0x21fda29: mov    r14,rax
    0x21fda2c: mov    rdi,rbx
    0x21fda2f: call   1e79f60 <operator delete(void*)@plt>
    0x21fda34: mov    rdi,r14
    0x21fda37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fd9a0";
}
// XP2 pending 0x21fda40
const char * GameCore::Definition::GreatWorkModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fda40: lea    rax,[rip+0xc3ec2c]        # 2e3c673 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a53>
    0x21fda47: ret
    */
    throw "TODO: reconstruct 0x21fda40";
}
// XP2 pending 0x21fda50
const char * GameCore::Definition::GreatWorkModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fda50: lea    rax,[rip+0xc3ec44]        # 2e3c69b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a7b>
    0x21fda57: ret
    */
    throw "TODO: reconstruct 0x21fda50";
}
#endif // XP2 scaffold
