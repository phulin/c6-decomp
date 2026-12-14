
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartState
// XP2 pending 0x222c650
GameCore::Definition::DiplomaticStartState::DiplomaticStartState() {
    /* XP2 assembly
    0x222c650: push   r15
    0x222c652: push   r14
    0x222c654: push   r12
    0x222c656: push   rbx
    0x222c657: push   rax
    0x222c658: mov    rbx,rdi
    0x222c65b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c660: mov    rax,QWORD PTR [rip+0x18dc589]        # 3b08bf0 <vtable for GameCore::Definition::DiplomaticStartState+0xe4648>
    0x222c667: add    rax,0x10
    0x222c66b: mov    QWORD PTR [rbx],rax
    0x222c66e: lea    r14,[rbx+0x18]
    0x222c672: mov    rdi,r14
    0x222c675: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c67a: lea    r12,[rbx+0x20]
    0x222c67e: mov    rdi,r12
    0x222c681: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c686: lea    rdi,[rbx+0x28]
    0x222c68a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c68f: add    rsp,0x8
    0x222c693: pop    rbx
    0x222c694: pop    r12
    0x222c696: pop    r14
    0x222c698: pop    r15
    0x222c69a: ret
    0x222c69b: mov    r15,rax
    0x222c69e: mov    rdi,r12
    0x222c6a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c6a6: jmp    222c6ab
    0x222c6a8: mov    r15,rax
    0x222c6ab: mov    rdi,r14
    0x222c6ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c6b3: jmp    222c6b8
    0x222c6b5: mov    r15,rax
    0x222c6b8: mov    rdi,rbx
    0x222c6bb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c6c0: mov    rdi,r15
    0x222c6c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c650";
}
// XP2 pending 0x227a7e0
GameCore::Definition::DiplomaticStartState::~DiplomaticStartState() {
    /* XP2 assembly
    0x227a7e0: push   rbx
    0x227a7e1: mov    rbx,rdi
    0x227a7e4: mov    rax,QWORD PTR [rip+0x188e405]        # 3b08bf0 <vtable for GameCore::Definition::DiplomaticStartState+0xe4648>
    0x227a7eb: add    rax,0x10
    0x227a7ef: mov    QWORD PTR [rbx],rax
    0x227a7f2: lea    rdi,[rbx+0x28]
    0x227a7f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a7fb: lea    rdi,[rbx+0x20]
    0x227a7ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a804: lea    rdi,[rbx+0x18]
    0x227a808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a80d: mov    rdi,rbx
    0x227a810: pop    rbx
    0x227a811: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a7e0";
}
// XP2 pending 0x227a820
GameCore::Definition::DiplomaticStartState::~DiplomaticStartState() {
    /* XP2 assembly
    0x227a820: push   rbx
    0x227a821: mov    rbx,rdi
    0x227a824: call   1f9fe80 <GameCore::Definition::DiplomaticStartState::~DiplomaticStartState()@plt>
    0x227a829: mov    rdi,rbx
    0x227a82c: pop    rbx
    0x227a82d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a820";
}
// XP2 pending 0x228b080
int32 GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b080: mov    eax,DWORD PTR [rdi+0x10]
    0x228b083: ret
    */
    throw "TODO: reconstruct 0x228b080";
}
// XP2 pending 0x222c6d0
void GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222c6d0: mov    DWORD PTR [rdi+0x10],esi
    0x222c6d3: ret
    */
    throw "TODO: reconstruct 0x222c6d0";
}
// XP2 pending 0x22bf3d0
void GameCore::Definition::DiplomaticStartState::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bf3d0: mov    DWORD PTR [rdi+0x14],esi
    0x22bf3d3: ret
    */
    throw "TODO: reconstruct 0x22bf3d0";
}
// XP2 pending 0x21f32b0
void GameCore::Definition::DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    /* XP2 assembly
    0x21f32b0: add    rdi,0x18
    0x21f32b4: test   rsi,rsi
    0x21f32b7: je     21f32be
    0x21f32b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f32b0";
}
// XP2 pending 0x21f32d0
void GameCore::Definition::DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    /* XP2 assembly
    0x21f32d0: add    rdi,0x20
    0x21f32d4: test   rsi,rsi
    0x21f32d7: je     21f32de
    0x21f32d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f32d0";
}
// XP2 pending 0x21f32f0
void GameCore::Definition::DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    /* XP2 assembly
    0x21f32f0: add    rdi,0x28
    0x21f32f4: test   rsi,rsi
    0x21f32f7: je     21f32fe
    0x21f32f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f32f0";
}
// XP2 pending 0x2096e70
const GameCore::Definition::DiplomaticState * GameCore::Definition::DiplomaticStartState::GetDiplomaticStateReference() const {
    /* XP2 assembly
    0x2096e70: mov    rax,QWORD PTR [rdi+0x30]
    0x2096e74: ret
    */
    throw "TODO: reconstruct 0x2096e70";
}
// XP2 pending 0x228c130
void GameCore::Definition::DiplomaticStartState::SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference) {
    /* XP2 assembly
    0x228c130: mov    QWORD PTR [rdi+0x30],rsi
    0x228c134: ret
    */
    throw "TODO: reconstruct 0x228c130";
}
// XP2 pending 0x2096e60
const GameCore::Definition::CivilizationLevel * GameCore::Definition::DiplomaticStartState::GetOpponentCivLevelReference() const {
    /* XP2 assembly
    0x2096e60: mov    rax,QWORD PTR [rdi+0x38]
    0x2096e64: ret
    */
    throw "TODO: reconstruct 0x2096e60";
}
// XP2 pending 0x228c1b0
void GameCore::Definition::DiplomaticStartState::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228c1b0: mov    QWORD PTR [rdi+0x38],rsi
    0x228c1b4: ret
    */
    throw "TODO: reconstruct 0x228c1b0";
}
// XP2 pending 0x228c1e0
void GameCore::Definition::DiplomaticStartState::SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference) {
    /* XP2 assembly
    0x228c1e0: mov    QWORD PTR [rdi+0x40],rsi
    0x228c1e4: ret
    */
    throw "TODO: reconstruct 0x228c1e0";
}
// XP2 pending 0x231b8a0
void GameCore::Definition::DiplomaticStartState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8a0: ret
    */
    throw "TODO: reconstruct 0x231b8a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateCollectionBuilder
// XP2 pending 0x21f3310
GameCore::Definition::DiplomaticStartState * GameCore::Definition::DiplomaticStartStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3310: push   r14
    0x21f3312: push   rbx
    0x21f3313: push   rax
    0x21f3314: mov    r14,rdi
    0x21f3317: mov    edi,0x48
    0x21f331c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3321: mov    rbx,rax
    0x21f3324: xorps  xmm0,xmm0
    0x21f3327: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f332b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f332f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3333: movaps XMMWORD PTR [rbx],xmm0
    0x21f3336: mov    QWORD PTR [rbx+0x40],0x0
    0x21f333e: mov    rdi,rbx
    0x21f3341: call   1e3f4e0 <GameCore::Definition::DiplomaticStartState::DiplomaticStartState()@plt>
    0x21f3346: mov    rax,QWORD PTR [r14]
    0x21f3349: xor    esi,esi
    0x21f334b: mov    rdi,r14
    0x21f334e: call   QWORD PTR [rax+0xf8]
    0x21f3354: mov    rdi,rbx
    0x21f3357: mov    esi,eax
    0x21f3359: call   1e7e740 <GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int)@plt>
    0x21f335e: mov    rax,QWORD PTR [r14]
    0x21f3361: mov    esi,0x1
    0x21f3366: mov    rdi,r14
    0x21f3369: call   QWORD PTR [rax+0xe8]
    0x21f336f: mov    rdi,rbx
    0x21f3372: mov    rsi,rax
    0x21f3375: call   1ed7380 <GameCore::Definition::DiplomaticStartState::SetDiplomaticStateType(char const*)@plt>
    0x21f337a: mov    rax,QWORD PTR [r14]
    0x21f337d: mov    esi,0x2
    0x21f3382: mov    rdi,r14
    0x21f3385: call   QWORD PTR [rax+0xe8]
    0x21f338b: mov    rdi,rbx
    0x21f338e: mov    rsi,rax
    0x21f3391: call   1e0cf20 <GameCore::Definition::DiplomaticStartState::SetOpponentCivLevel(char const*)@plt>
    0x21f3396: mov    rax,QWORD PTR [r14]
    0x21f3399: mov    esi,0x3
    0x21f339e: mov    rdi,r14
    0x21f33a1: call   QWORD PTR [rax+0xe8]
    0x21f33a7: mov    rdi,rbx
    0x21f33aa: mov    rsi,rax
    0x21f33ad: call   1e37500 <GameCore::Definition::DiplomaticStartState::SetPlayerCivLevel(char const*)@plt>
    0x21f33b2: mov    rax,rbx
    0x21f33b5: add    rsp,0x8
    0x21f33b9: pop    rbx
    0x21f33ba: pop    r14
    0x21f33bc: ret
    0x21f33bd: mov    r14,rax
    0x21f33c0: mov    rdi,rbx
    0x21f33c3: call   1e79f60 <operator delete(void*)@plt>
    0x21f33c8: mov    rdi,r14
    0x21f33cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3310";
}
// XP2 pending 0x21f33d0
const char * GameCore::Definition::DiplomaticStartStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f33d0: lea    rax,[rip+0xc45df1]        # 2e391c8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x35a8>
    0x21f33d7: ret
    */
    throw "TODO: reconstruct 0x21f33d0";
}
// XP2 pending 0x21f33e0
const char * GameCore::Definition::DiplomaticStartStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f33e0: lea    rax,[rip+0xc45e0c]        # 2e391f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x35d3>
    0x21f33e7: ret
    */
    throw "TODO: reconstruct 0x21f33e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder
// XP2 pending 0x228c0f0
const char * GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c0f0: lea    rax,[rip+0xbbd0c5]        # 2e491bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1359c>
    0x228c0f7: ret
    */
    throw "TODO: reconstruct 0x228c0f0";
}
// XP2 pending 0x228c120
void GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference) {
    /* XP2 assembly
    0x228c120: jmp    1ea9940 <GameCore::Definition::DiplomaticStartState::SetDiplomaticStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    throw "TODO: reconstruct 0x228c120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder
// XP2 pending 0x228c140
const char * GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c140: lea    rax,[rip+0xbbd122]        # 2e49269 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13649>
    0x228c147: ret
    */
    throw "TODO: reconstruct 0x228c140";
}
// XP2 pending 0x228c1a0
void GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228c1a0: jmp    1ef3ce0 <GameCore::Definition::DiplomaticStartState::SetOpponentCivLevelReference(GameCore::Definition::CivilizationLevel const*)@plt>
    */
    throw "TODO: reconstruct 0x228c1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder
// XP2 pending 0x228c1c0
const char * GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c1c0: lea    rax,[rip+0xbbd15a]        # 2e49321 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13701>
    0x228c1c7: ret
    */
    throw "TODO: reconstruct 0x228c1c0";
}
// XP2 pending 0x228c1d0
void GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference) {
    /* XP2 assembly
    0x228c1d0: jmp    1fb6b40 <GameCore::Definition::DiplomaticStartState::SetPlayerCivLevelReference(GameCore::Definition::CivilizationLevel const*)@plt>
    */
    throw "TODO: reconstruct 0x228c1d0";
}
#endif // XP2 scaffold
