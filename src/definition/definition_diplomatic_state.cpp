
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticState
// XP2 pending 0x222c9e0
GameCore::Definition::DiplomaticState::DiplomaticState() {
    /* XP2 assembly
    0x222c9e0: push   r15
    0x222c9e2: push   r14
    0x222c9e4: push   rbx
    0x222c9e5: mov    rbx,rdi
    0x222c9e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c9ed: mov    rax,QWORD PTR [rip+0x18dcd9c]        # 3b09790 <vtable for GameCore::Definition::DiplomaticState+0xe51a8>
    0x222c9f4: add    rax,0x10
    0x222c9f8: mov    QWORD PTR [rbx],rax
    0x222c9fb: lea    r14,[rbx+0x28]
    0x222c9ff: mov    rdi,r14
    0x222ca02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ca07: lea    rdi,[rbx+0x30]
    0x222ca0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ca10: lea    rdi,[rbx+0x38]
    0x222ca14: call   1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222ca19: lea    rdi,[rbx+0x50]
    0x222ca1d: call   1ea9550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::DefinitionReferenceCollection()@plt>
    0x222ca22: add    rbx,0x68
    0x222ca26: mov    rdi,rbx
    0x222ca29: pop    rbx
    0x222ca2a: pop    r14
    0x222ca2c: pop    r15
    0x222ca2e: jmp    1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222ca33: mov    r15,rax
    0x222ca36: mov    rdi,r14
    0x222ca39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222ca3e: jmp    222ca43
    0x222ca40: mov    r15,rax
    0x222ca43: mov    rdi,rbx
    0x222ca46: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222ca4b: mov    rdi,r15
    0x222ca4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c9e0";
}
// XP2 pending 0x227a860
GameCore::Definition::DiplomaticState::~DiplomaticState() {
    /* XP2 assembly
    0x227a860: push   rbx
    0x227a861: mov    rbx,rdi
    0x227a864: mov    rax,QWORD PTR [rip+0x188ef25]        # 3b09790 <vtable for GameCore::Definition::DiplomaticState+0xe51a8>
    0x227a86b: add    rax,0x10
    0x227a86f: mov    QWORD PTR [rbx],rax
    0x227a872: lea    rdi,[rbx+0x68]
    0x227a876: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x227a87b: lea    rdi,[rbx+0x50]
    0x227a87f: call   1edc2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::~DefinitionReferenceCollection()@plt>
    0x227a884: lea    rdi,[rbx+0x38]
    0x227a888: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x227a88d: lea    rdi,[rbx+0x30]
    0x227a891: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a896: lea    rdi,[rbx+0x28]
    0x227a89a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a89f: mov    rdi,rbx
    0x227a8a2: pop    rbx
    0x227a8a3: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a860";
}
// XP2 pending 0x227a8b0
GameCore::Definition::DiplomaticState::~DiplomaticState() {
    /* XP2 assembly
    0x227a8b0: push   rbx
    0x227a8b1: mov    rbx,rdi
    0x227a8b4: call   1f78730 <GameCore::Definition::DiplomaticState::~DiplomaticState()@plt>
    0x227a8b9: mov    rdi,rbx
    0x227a8bc: pop    rbx
    0x227a8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a8b0";
}
// XP2 pending 0x228bd80
int32 GameCore::Definition::DiplomaticState::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228bd80: mov    eax,DWORD PTR [rdi+0x10]
    0x228bd83: ret
    */
    throw "TODO: reconstruct 0x228bd80";
}
// XP2 pending 0x222ca60
void GameCore::Definition::DiplomaticState::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222ca60: mov    DWORD PTR [rdi+0x10],esi
    0x222ca63: ret
    */
    throw "TODO: reconstruct 0x222ca60";
}
// XP2 pending 0x2096ab0
uint32 GameCore::Definition::DiplomaticState::GetCollectionIndex() const {
    /* XP2 assembly
    0x2096ab0: mov    eax,DWORD PTR [rdi+0x14]
    0x2096ab3: ret
    */
    throw "TODO: reconstruct 0x2096ab0";
}
// XP2 pending 0x22bf6f0
void GameCore::Definition::DiplomaticState::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bf6f0: mov    DWORD PTR [rdi+0x14],esi
    0x22bf6f3: ret
    */
    throw "TODO: reconstruct 0x22bf6f0";
}
// XP2 pending 0x2097f50
uint32 GameCore::Definition::DiplomaticState::GetTypeHash() const {
    /* XP2 assembly
    0x2097f50: mov    eax,DWORD PTR [rdi+0x18]
    0x2097f53: ret
    */
    throw "TODO: reconstruct 0x2097f50";
}
// XP2 pending 0x231b8e0
const char * GameCore::Definition::DiplomaticState::GetTypeName() const {
    /* XP2 assembly
    0x231b8e0: add    rdi,0x30
    0x231b8e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b8e0";
}
// XP2 pending 0x2096fe0
int32 GameCore::Definition::DiplomaticState::GetDiplomaticYieldBonus() const {
    /* XP2 assembly
    0x2096fe0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2096fe3: ret
    */
    throw "TODO: reconstruct 0x2096fe0";
}
// XP2 pending 0x222ca70
void GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int32 diplomaticYieldBonus) {
    /* XP2 assembly
    0x222ca70: mov    DWORD PTR [rdi+0x1c],esi
    0x222ca73: ret
    */
    throw "TODO: reconstruct 0x222ca70";
}
// XP2 pending 0x295c680
const char * GameCore::Definition::DiplomaticState::GetName() const {
    /* XP2 assembly
    0x295c680: add    rdi,0x28
    0x295c684: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c680";
}
// XP2 pending 0x21f3420
void GameCore::Definition::DiplomaticState::SetName(const char * name) {
    /* XP2 assembly
    0x21f3420: add    rdi,0x28
    0x21f3424: test   rsi,rsi
    0x21f3427: je     21f342e
    0x21f3429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f342e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f3420";
}
// XP2 pending 0x222ca80
void GameCore::Definition::DiplomaticState::SetRelationshipLevel(int32 relationshipLevel) {
    /* XP2 assembly
    0x222ca80: mov    DWORD PTR [rdi+0x20],esi
    0x222ca83: ret
    */
    throw "TODO: reconstruct 0x222ca80";
}
// XP2 pending 0x2096fd0
const char * GameCore::Definition::DiplomaticState::GetStateType() const {
    /* XP2 assembly
    0x2096fd0: add    rdi,0x30
    0x2096fd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2096fd0";
}
// XP2 pending 0x21f3440
void GameCore::Definition::DiplomaticState::SetStateType(const char * stateType) {
    /* XP2 assembly
    0x21f3440: push   r14
    0x21f3442: push   rbx
    0x21f3443: push   rax
    0x21f3444: mov    rbx,rsi
    0x21f3447: mov    r14,rdi
    0x21f344a: lea    rdi,[r14+0x30]
    0x21f344e: test   rbx,rbx
    0x21f3451: je     21f3465
    0x21f3453: mov    rsi,rbx
    0x21f3456: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f345b: mov    rdi,rbx
    0x21f345e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3463: jmp    21f346c
    0x21f3465: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f346a: xor    eax,eax
    0x21f346c: mov    DWORD PTR [r14+0x18],eax
    0x21f3470: add    rsp,0x8
    0x21f3474: pop    rbx
    0x21f3475: pop    r14
    0x21f3477: ret
    */
    throw "TODO: reconstruct 0x21f3440";
}
// XP2 pending 0x2096c70
const GameCore::Definition::DiplomaticStateActionReferenceCollection & GameCore::Definition::DiplomaticState::GetTransitionActionCollection() const {
    /* XP2 assembly
    0x2096c70: lea    rax,[rdi+0x38]
    0x2096c74: ret
    */
    throw "TODO: reconstruct 0x2096c70";
}
// XP2 pending 0x228c4f0
void GameCore::Definition::DiplomaticState::SetTransitionActionCollection(GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    /* XP2 assembly
    0x228c4f0: add    rdi,0x38
    0x228c4f4: jmp    1e49e60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c4f0";
}
// XP2 pending 0x2097080
const GameCore::Definition::DiplomaticStateTransitionReferenceCollection & GameCore::Definition::DiplomaticState::GetTransitionsOut() const {
    /* XP2 assembly
    0x2097080: lea    rax,[rdi+0x50]
    0x2097084: ret
    */
    throw "TODO: reconstruct 0x2097080";
}
// XP2 pending 0x228c870
void GameCore::Definition::DiplomaticState::SetTransitionsOut(GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    /* XP2 assembly
    0x228c870: add    rdi,0x50
    0x228c874: jmp    1e01780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c870";
}
// XP2 pending 0x228c930
void GameCore::Definition::DiplomaticState::SetValidActions(GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions) {
    /* XP2 assembly
    0x228c930: add    rdi,0x68
    0x228c934: jmp    1e49e60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c930";
}
// XP2 pending 0x231b8b0
void GameCore::Definition::DiplomaticState::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b8b0: push   r14
    0x231b8b2: push   rbx
    0x231b8b3: push   rax
    0x231b8b4: mov    r14,rsi
    0x231b8b7: mov    rbx,rdi
    0x231b8ba: call   1e95210 <GameCore::Definition::DiplomaticState::GetTypeName() const@plt>
    0x231b8bf: mov    rdi,rbx
    0x231b8c2: mov    rsi,r14
    0x231b8c5: mov    rdx,rax
    0x231b8c8: add    rsp,0x8
    0x231b8cc: pop    rbx
    0x231b8cd: pop    r14
    0x231b8cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateCollectionBuilder
// XP2 pending 0x21f3480
GameCore::Definition::DiplomaticState * GameCore::Definition::DiplomaticStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3480: push   r14
    0x21f3482: push   rbx
    0x21f3483: push   rax
    0x21f3484: mov    r14,rdi
    0x21f3487: mov    edi,0x80
    0x21f348c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3491: mov    rbx,rax
    0x21f3494: xorps  xmm0,xmm0
    0x21f3497: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21f349b: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21f349f: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21f34a3: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f34a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f34ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f34af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f34b3: movaps XMMWORD PTR [rbx],xmm0
    0x21f34b6: mov    rdi,rbx
    0x21f34b9: call   1f25430 <GameCore::Definition::DiplomaticState::DiplomaticState()@plt>
    0x21f34be: mov    rax,QWORD PTR [r14]
    0x21f34c1: xor    esi,esi
    0x21f34c3: mov    rdi,r14
    0x21f34c6: call   QWORD PTR [rax+0xf8]
    0x21f34cc: mov    rdi,rbx
    0x21f34cf: mov    esi,eax
    0x21f34d1: call   1fb0900 <GameCore::Definition::DiplomaticState::SetDatabaseRowId(int)@plt>
    0x21f34d6: mov    rax,QWORD PTR [r14]
    0x21f34d9: mov    esi,0x1
    0x21f34de: mov    rdi,r14
    0x21f34e1: call   QWORD PTR [rax+0xf8]
    0x21f34e7: mov    rdi,rbx
    0x21f34ea: mov    esi,eax
    0x21f34ec: call   1e54200 <GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int)@plt>
    0x21f34f1: mov    rax,QWORD PTR [r14]
    0x21f34f4: mov    esi,0x2
    0x21f34f9: mov    rdi,r14
    0x21f34fc: call   QWORD PTR [rax+0xe8]
    0x21f3502: mov    rdi,rbx
    0x21f3505: mov    rsi,rax
    0x21f3508: call   1e2c4d0 <GameCore::Definition::DiplomaticState::SetName(char const*)@plt>
    0x21f350d: mov    rax,QWORD PTR [r14]
    0x21f3510: mov    esi,0x3
    0x21f3515: mov    rdi,r14
    0x21f3518: call   QWORD PTR [rax+0xf8]
    0x21f351e: mov    rdi,rbx
    0x21f3521: mov    esi,eax
    0x21f3523: call   1e27c40 <GameCore::Definition::DiplomaticState::SetRelationshipLevel(int)@plt>
    0x21f3528: mov    rax,QWORD PTR [r14]
    0x21f352b: mov    esi,0x4
    0x21f3530: mov    rdi,r14
    0x21f3533: call   QWORD PTR [rax+0xe8]
    0x21f3539: mov    rdi,rbx
    0x21f353c: mov    rsi,rax
    0x21f353f: call   1e875d0 <GameCore::Definition::DiplomaticState::SetStateType(char const*)@plt>
    0x21f3544: mov    rax,rbx
    0x21f3547: add    rsp,0x8
    0x21f354b: pop    rbx
    0x21f354c: pop    r14
    0x21f354e: ret
    0x21f354f: mov    r14,rax
    0x21f3552: mov    rdi,rbx
    0x21f3555: call   1e79f60 <operator delete(void*)@plt>
    0x21f355a: mov    rdi,r14
    0x21f355d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3480";
}
// XP2 pending 0x21f3570
const char * GameCore::Definition::DiplomaticStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3570: lea    rax,[rip+0xc45cea]        # 2e39261 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3641>
    0x21f3577: ret
    */
    throw "TODO: reconstruct 0x21f3570";
}
// XP2 pending 0x21f3580
const char * GameCore::Definition::DiplomaticStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3580: lea    rax,[rip+0xc45d00]        # 2e39287 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3667>
    0x21f3587: ret
    */
    throw "TODO: reconstruct 0x21f3580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder
// XP2 pending 0x228c1f0
const char * GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c1f0: lea    rax,[rip+0xbbd1e0]        # 2e493d7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x137b7>
    0x228c1f7: ret
    */
    throw "TODO: reconstruct 0x228c1f0";
}
// XP2 pending 0x228c2a0
void GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    /* XP2 assembly
    0x228c2a0: jmp    1f2f420 <GameCore::Definition::DiplomaticState::SetTransitionActionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder
// XP2 pending 0x228c590
const char * GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c590: lea    rax,[rip+0xbbcee4]        # 2e4947b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1385b>
    0x228c597: ret
    */
    throw "TODO: reconstruct 0x228c590";
}
// XP2 pending 0x228c620
void GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    /* XP2 assembly
    0x228c620: jmp    1edc8e0 <GameCore::Definition::DiplomaticState::SetTransitionsOut(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder
// XP2 pending 0x228c910
const char * GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c910: lea    rax,[rip+0xbbcc04]        # 2e4951b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x138fb>
    0x228c917: ret
    */
    throw "TODO: reconstruct 0x228c910";
}
// XP2 pending 0x228c920
void GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions) {
    /* XP2 assembly
    0x228c920: jmp    1e01e90 <GameCore::Definition::DiplomaticState::SetValidActions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x228c920";
}
#endif // XP2 scaffold
