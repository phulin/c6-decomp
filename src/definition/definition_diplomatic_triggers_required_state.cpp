
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredState
// XP2 pending 0x222da20
GameCore::Definition::DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState() {
    /* XP2 assembly
    0x222da20: push   r15
    0x222da22: push   r14
    0x222da24: push   rbx
    0x222da25: mov    rbx,rdi
    0x222da28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222da2d: mov    rax,QWORD PTR [rip+0x18dee84]        # 3b0c8b8 <vtable for GameCore::Definition::DiplomaticTriggers_RequiredState+0xe8190>
    0x222da34: add    rax,0x10
    0x222da38: mov    QWORD PTR [rbx],rax
    0x222da3b: lea    r14,[rbx+0x18]
    0x222da3f: mov    rdi,r14
    0x222da42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222da47: lea    rdi,[rbx+0x20]
    0x222da4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222da50: pop    rbx
    0x222da51: pop    r14
    0x222da53: pop    r15
    0x222da55: ret
    0x222da56: mov    r15,rax
    0x222da59: mov    rdi,r14
    0x222da5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222da61: jmp    222da66
    0x222da63: mov    r15,rax
    0x222da66: mov    rdi,rbx
    0x222da69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222da6e: mov    rdi,r15
    0x222da71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222da20";
}
// XP2 pending 0x227aa90
GameCore::Definition::DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() {
    /* XP2 assembly
    0x227aa90: push   rbx
    0x227aa91: mov    rbx,rdi
    0x227aa94: mov    rax,QWORD PTR [rip+0x1891e1d]        # 3b0c8b8 <vtable for GameCore::Definition::DiplomaticTriggers_RequiredState+0xe8190>
    0x227aa9b: add    rax,0x10
    0x227aa9f: mov    QWORD PTR [rbx],rax
    0x227aaa2: lea    rdi,[rbx+0x20]
    0x227aaa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aaab: lea    rdi,[rbx+0x18]
    0x227aaaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aab4: mov    rdi,rbx
    0x227aab7: pop    rbx
    0x227aab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227aa90";
}
// XP2 pending 0x227aac0
GameCore::Definition::DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() {
    /* XP2 assembly
    0x227aac0: push   rbx
    0x227aac1: mov    rbx,rdi
    0x227aac4: call   1f0c100 <GameCore::Definition::DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState()@plt>
    0x227aac9: mov    rdi,rbx
    0x227aacc: pop    rbx
    0x227aacd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227aac0";
}
// XP2 pending 0x228cc10
int32 GameCore::Definition::DiplomaticTriggers_RequiredState::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cc10: mov    eax,DWORD PTR [rdi+0x10]
    0x228cc13: ret
    */
    throw "TODO: reconstruct 0x228cc10";
}
// XP2 pending 0x222da80
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222da80: mov    DWORD PTR [rdi+0x10],esi
    0x222da83: ret
    */
    throw "TODO: reconstruct 0x222da80";
}
// XP2 pending 0x22c0ff0
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c0ff0: mov    DWORD PTR [rdi+0x14],esi
    0x22c0ff3: ret
    */
    throw "TODO: reconstruct 0x22c0ff0";
}
// XP2 pending 0x21f3eb0
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetRequiredState(const char * requiredState) {
    /* XP2 assembly
    0x21f3eb0: add    rdi,0x18
    0x21f3eb4: test   rsi,rsi
    0x21f3eb7: je     21f3ebe
    0x21f3eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f3eb0";
}
// XP2 pending 0x21f3ed0
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x21f3ed0: add    rdi,0x20
    0x21f3ed4: test   rsi,rsi
    0x21f3ed7: je     21f3ede
    0x21f3ed9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3ede: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f3ed0";
}
// XP2 pending 0x228cc30
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetStateReference(const GameCore::Definition::DiplomaticState * stateReference) {
    /* XP2 assembly
    0x228cc30: mov    QWORD PTR [rdi+0x28],rsi
    0x228cc34: ret
    */
    throw "TODO: reconstruct 0x228cc30";
}
// XP2 pending 0x231b960
void GameCore::Definition::DiplomaticTriggers_RequiredState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b960: ret
    */
    throw "TODO: reconstruct 0x231b960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder
// XP2 pending 0x21f3ef0
GameCore::Definition::DiplomaticTriggers_RequiredState * GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3ef0: push   r14
    0x21f3ef2: push   rbx
    0x21f3ef3: push   rax
    0x21f3ef4: mov    r14,rdi
    0x21f3ef7: mov    edi,0x30
    0x21f3efc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3f01: mov    rbx,rax
    0x21f3f04: xorps  xmm0,xmm0
    0x21f3f07: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f3f0b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3f0f: movaps XMMWORD PTR [rbx],xmm0
    0x21f3f12: mov    rdi,rbx
    0x21f3f15: call   1e6ddf0 <GameCore::Definition::DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState()@plt>
    0x21f3f1a: mov    rax,QWORD PTR [r14]
    0x21f3f1d: xor    esi,esi
    0x21f3f1f: mov    rdi,r14
    0x21f3f22: call   QWORD PTR [rax+0xf8]
    0x21f3f28: mov    rdi,rbx
    0x21f3f2b: mov    esi,eax
    0x21f3f2d: call   1ea6c30 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetDatabaseRowId(int)@plt>
    0x21f3f32: mov    rax,QWORD PTR [r14]
    0x21f3f35: mov    esi,0x1
    0x21f3f3a: mov    rdi,r14
    0x21f3f3d: call   QWORD PTR [rax+0xe8]
    0x21f3f43: mov    rdi,rbx
    0x21f3f46: mov    rsi,rax
    0x21f3f49: call   1e11910 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetRequiredState(char const*)@plt>
    0x21f3f4e: mov    rax,QWORD PTR [r14]
    0x21f3f51: mov    esi,0x2
    0x21f3f56: mov    rdi,r14
    0x21f3f59: call   QWORD PTR [rax+0xe8]
    0x21f3f5f: mov    rdi,rbx
    0x21f3f62: mov    rsi,rax
    0x21f3f65: call   1e77850 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetTriggerType(char const*)@plt>
    0x21f3f6a: mov    rax,rbx
    0x21f3f6d: add    rsp,0x8
    0x21f3f71: pop    rbx
    0x21f3f72: pop    r14
    0x21f3f74: ret
    0x21f3f75: mov    r14,rax
    0x21f3f78: mov    rdi,rbx
    0x21f3f7b: call   1e79f60 <operator delete(void*)@plt>
    0x21f3f80: mov    rdi,r14
    0x21f3f83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3ef0";
}
// XP2 pending 0x21f3f90
const char * GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3f90: lea    rax,[rip+0xc45654]        # 2e395eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x39cb>
    0x21f3f97: ret
    */
    throw "TODO: reconstruct 0x21f3f90";
}
// XP2 pending 0x21f3fa0
const char * GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3fa0: lea    rax,[rip+0xc4567b]        # 2e39622 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3a02>
    0x21f3fa7: ret
    */
    throw "TODO: reconstruct 0x21f3fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder
// XP2 pending 0x228cbe0
const char * GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cbe0: lea    rax,[rip+0xbbd06f]        # 2e49c56 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14036>
    0x228cbe7: ret
    */
    throw "TODO: reconstruct 0x228cbe0";
}
// XP2 pending 0x228cc20
void GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * diplomaticTriggers_RequiredState, const GameCore::Definition::DiplomaticState * stateReference) {
    /* XP2 assembly
    0x228cc20: jmp    1e43420 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    throw "TODO: reconstruct 0x228cc20";
}
#endif // XP2 scaffold
