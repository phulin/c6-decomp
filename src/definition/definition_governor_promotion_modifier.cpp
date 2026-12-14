
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifier
// XP2 pending 0x2237180
GameCore::Definition::GovernorPromotionModifier::GovernorPromotionModifier() {
    /* XP2 assembly
    0x2237180: push   r15
    0x2237182: push   r14
    0x2237184: push   rbx
    0x2237185: mov    rbx,rdi
    0x2237188: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223718d: mov    rax,QWORD PTR [rip+0x18e4534]        # 3b1b6c8 <vtable for GameCore::Definition::GovernorPromotionModifier+0xf61e0>
    0x2237194: add    rax,0x10
    0x2237198: mov    QWORD PTR [rbx],rax
    0x223719b: lea    r14,[rbx+0x18]
    0x223719f: mov    rdi,r14
    0x22371a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22371a7: lea    rdi,[rbx+0x20]
    0x22371ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22371b0: pop    rbx
    0x22371b1: pop    r14
    0x22371b3: pop    r15
    0x22371b5: ret
    0x22371b6: mov    r15,rax
    0x22371b9: mov    rdi,r14
    0x22371bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22371c1: jmp    22371c6
    0x22371c3: mov    r15,rax
    0x22371c6: mov    rdi,rbx
    0x22371c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22371ce: mov    rdi,r15
    0x22371d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237180";
}
// XP2 pending 0x227c9f0
GameCore::Definition::GovernorPromotionModifier::~GovernorPromotionModifier() {
    /* XP2 assembly
    0x227c9f0: push   rbx
    0x227c9f1: mov    rbx,rdi
    0x227c9f4: mov    rax,QWORD PTR [rip+0x189eccd]        # 3b1b6c8 <vtable for GameCore::Definition::GovernorPromotionModifier+0xf61e0>
    0x227c9fb: add    rax,0x10
    0x227c9ff: mov    QWORD PTR [rbx],rax
    0x227ca02: lea    rdi,[rbx+0x20]
    0x227ca06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca0b: lea    rdi,[rbx+0x18]
    0x227ca0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca14: mov    rdi,rbx
    0x227ca17: pop    rbx
    0x227ca18: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c9f0";
}
// XP2 pending 0x227ca20
GameCore::Definition::GovernorPromotionModifier::~GovernorPromotionModifier() {
    /* XP2 assembly
    0x227ca20: push   rbx
    0x227ca21: mov    rbx,rdi
    0x227ca24: call   1e5bcd0 <GameCore::Definition::GovernorPromotionModifier::~GovernorPromotionModifier()@plt>
    0x227ca29: mov    rdi,rbx
    0x227ca2c: pop    rbx
    0x227ca2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ca20";
}
// XP2 pending 0x2295a80
int32 GameCore::Definition::GovernorPromotionModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295a80: mov    eax,DWORD PTR [rdi+0x10]
    0x2295a83: ret
    */
    throw "TODO: reconstruct 0x2295a80";
}
// XP2 pending 0x22371e0
void GameCore::Definition::GovernorPromotionModifier::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22371e0: mov    DWORD PTR [rdi+0x10],esi
    0x22371e3: ret
    */
    throw "TODO: reconstruct 0x22371e0";
}
// XP2 pending 0x22d6bf0
void GameCore::Definition::GovernorPromotionModifier::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d6bf0: mov    DWORD PTR [rdi+0x14],esi
    0x22d6bf3: ret
    */
    throw "TODO: reconstruct 0x22d6bf0";
}
// XP2 pending 0x21fbcd0
void GameCore::Definition::GovernorPromotionModifier::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbcd0: add    rdi,0x18
    0x21fbcd4: test   rsi,rsi
    0x21fbcd7: je     21fbcde
    0x21fbcd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbcde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbcd0";
}
// XP2 pending 0x21fbcf0
void GameCore::Definition::GovernorPromotionModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21fbcf0: add    rdi,0x20
    0x21fbcf4: test   rsi,rsi
    0x21fbcf7: je     21fbcfe
    0x21fbcf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbcfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbcf0";
}
// XP2 pending 0x2295aa0
void GameCore::Definition::GovernorPromotionModifier::SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference) {
    /* XP2 assembly
    0x2295aa0: mov    QWORD PTR [rdi+0x28],rsi
    0x2295aa4: ret
    */
    throw "TODO: reconstruct 0x2295aa0";
}
// XP2 pending 0x231c650
void GameCore::Definition::GovernorPromotionModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c650: ret
    */
    throw "TODO: reconstruct 0x231c650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifierCollectionBuilder
// XP2 pending 0x21fbd10
GameCore::Definition::GovernorPromotionModifier * GameCore::Definition::GovernorPromotionModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbd10: push   r14
    0x21fbd12: push   rbx
    0x21fbd13: push   rax
    0x21fbd14: mov    r14,rdi
    0x21fbd17: mov    edi,0x30
    0x21fbd1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbd21: mov    rbx,rax
    0x21fbd24: xorps  xmm0,xmm0
    0x21fbd27: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fbd2b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbd2f: movaps XMMWORD PTR [rbx],xmm0
    0x21fbd32: mov    rdi,rbx
    0x21fbd35: call   1f37c20 <GameCore::Definition::GovernorPromotionModifier::GovernorPromotionModifier()@plt>
    0x21fbd3a: mov    rax,QWORD PTR [r14]
    0x21fbd3d: xor    esi,esi
    0x21fbd3f: mov    rdi,r14
    0x21fbd42: call   QWORD PTR [rax+0xf8]
    0x21fbd48: mov    rdi,rbx
    0x21fbd4b: mov    esi,eax
    0x21fbd4d: call   1f69cc0 <GameCore::Definition::GovernorPromotionModifier::SetDatabaseRowId(int)@plt>
    0x21fbd52: mov    rax,QWORD PTR [r14]
    0x21fbd55: mov    esi,0x1
    0x21fbd5a: mov    rdi,r14
    0x21fbd5d: call   QWORD PTR [rax+0xe8]
    0x21fbd63: mov    rdi,rbx
    0x21fbd66: mov    rsi,rax
    0x21fbd69: call   1e89c10 <GameCore::Definition::GovernorPromotionModifier::SetGovernorPromotionType(char const*)@plt>
    0x21fbd6e: mov    rax,QWORD PTR [r14]
    0x21fbd71: mov    esi,0x2
    0x21fbd76: mov    rdi,r14
    0x21fbd79: call   QWORD PTR [rax+0xe8]
    0x21fbd7f: mov    rdi,rbx
    0x21fbd82: mov    rsi,rax
    0x21fbd85: call   1f847a0 <GameCore::Definition::GovernorPromotionModifier::SetModifierId(char const*)@plt>
    0x21fbd8a: mov    rax,rbx
    0x21fbd8d: add    rsp,0x8
    0x21fbd91: pop    rbx
    0x21fbd92: pop    r14
    0x21fbd94: ret
    0x21fbd95: mov    r14,rax
    0x21fbd98: mov    rdi,rbx
    0x21fbd9b: call   1e79f60 <operator delete(void*)@plt>
    0x21fbda0: mov    rdi,r14
    0x21fbda3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fbd10";
}
// XP2 pending 0x21fbdb0
const char * GameCore::Definition::GovernorPromotionModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbdb0: lea    rax,[rip+0xc3ff77]        # 2e3bd2e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x610e>
    0x21fbdb7: ret
    */
    throw "TODO: reconstruct 0x21fbdb0";
}
// XP2 pending 0x21fbdc0
const char * GameCore::Definition::GovernorPromotionModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbdc0: lea    rax,[rip+0xc3ff97]        # 2e3bd5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x613e>
    0x21fbdc7: ret
    */
    throw "TODO: reconstruct 0x21fbdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder
// XP2 pending 0x2295a50
const char * GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295a50: lea    rax,[rip+0xbb7e19]        # 2e4d870 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17c50>
    0x2295a57: ret
    */
    throw "TODO: reconstruct 0x2295a50";
}
// XP2 pending 0x2295a90
void GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference) {
    /* XP2 assembly
    0x2295a90: jmp    1f8fd40 <GameCore::Definition::GovernorPromotionModifier::SetGovernorPromotionReference(GameCore::Definition::GovernorPromotion const*)@plt>
    */
    throw "TODO: reconstruct 0x2295a90";
}
#endif // XP2 scaffold
