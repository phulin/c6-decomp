
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateAction
// XP2 pending 0x222ce20
GameCore::Definition::DiplomaticStateAction::DiplomaticStateAction() {
    /* XP2 assembly
    0x222ce20: push   r14
    0x222ce22: push   rbx
    0x222ce23: push   rax
    0x222ce24: mov    rbx,rdi
    0x222ce27: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222ce2c: mov    rax,QWORD PTR [rip+0x18e41fd]        # 3b11030 <vtable for GameCore::Definition::DiplomaticStateAction+0xeca08>
    0x222ce33: add    rax,0x10
    0x222ce37: mov    QWORD PTR [rbx],rax
    0x222ce3a: lea    rdi,[rbx+0x28]
    0x222ce3e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222ce43: add    rsp,0x8
    0x222ce47: pop    rbx
    0x222ce48: pop    r14
    0x222ce4a: ret
    0x222ce4b: mov    r14,rax
    0x222ce4e: mov    rdi,rbx
    0x222ce51: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222ce56: mov    rdi,r14
    0x222ce59: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ce20";
}
// XP2 pending 0x227a930
GameCore::Definition::DiplomaticStateAction::~DiplomaticStateAction() {
    /* XP2 assembly
    0x227a930: push   rbx
    0x227a931: mov    rbx,rdi
    0x227a934: mov    rax,QWORD PTR [rip+0x18966f5]        # 3b11030 <vtable for GameCore::Definition::DiplomaticStateAction+0xeca08>
    0x227a93b: add    rax,0x10
    0x227a93f: mov    QWORD PTR [rbx],rax
    0x227a942: lea    rdi,[rbx+0x28]
    0x227a946: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a94b: mov    rdi,rbx
    0x227a94e: pop    rbx
    0x227a94f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a930";
}
// XP2 pending 0x227a960
GameCore::Definition::DiplomaticStateAction::~DiplomaticStateAction() {
    /* XP2 assembly
    0x227a960: push   rbx
    0x227a961: mov    rbx,rdi
    0x227a964: call   1f81ab0 <GameCore::Definition::DiplomaticStateAction::~DiplomaticStateAction()@plt>
    0x227a969: mov    rdi,rbx
    0x227a96c: pop    rbx
    0x227a96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a960";
}
// XP2 pending 0x228c2b0
int32 GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c2b0: mov    eax,DWORD PTR [rdi+0x10]
    0x228c2b3: ret
    */
    throw "TODO: reconstruct 0x228c2b0";
}
// XP2 pending 0x222ce60
void GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222ce60: mov    DWORD PTR [rdi+0x10],esi
    0x222ce63: ret
    */
    throw "TODO: reconstruct 0x222ce60";
}
// XP2 pending 0x22bfee0
void GameCore::Definition::DiplomaticStateAction::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bfee0: mov    DWORD PTR [rdi+0x14],esi
    0x22bfee3: ret
    */
    throw "TODO: reconstruct 0x22bfee0";
}
// XP2 pending 0x2096bd0
bool GameCore::Definition::DiplomaticStateAction::IsAiAllowed() const {
    /* XP2 assembly
    0x2096bd0: mov    al,BYTE PTR [rdi+0x38]
    0x2096bd3: and    al,0x1
    0x2096bd5: ret
    */
    throw "TODO: reconstruct 0x2096bd0";
}
// XP2 pending 0x222ce70
void GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) {
    /* XP2 assembly
    0x222ce70: mov    al,BYTE PTR [rdi+0x38]
    0x222ce73: and    al,0xfe
    0x222ce75: or     al,sil
    0x222ce78: mov    BYTE PTR [rdi+0x38],al
    0x222ce7b: ret
    */
    throw "TODO: reconstruct 0x222ce70";
}
// XP2 pending 0x208c4e0
int32 GameCore::Definition::DiplomaticStateAction::GetCost() const {
    /* XP2 assembly
    0x208c4e0: mov    eax,DWORD PTR [rdi+0x18]
    0x208c4e3: ret
    */
    throw "TODO: reconstruct 0x208c4e0";
}
// XP2 pending 0x222ce80
void GameCore::Definition::DiplomaticStateAction::SetCost(int32 cost) {
    /* XP2 assembly
    0x222ce80: mov    DWORD PTR [rdi+0x18],esi
    0x222ce83: ret
    */
    throw "TODO: reconstruct 0x222ce80";
}
// XP2 pending 0x222ce90
void GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int32 diplomaticActionType) {
    /* XP2 assembly
    0x222ce90: mov    DWORD PTR [rdi+0x1c],esi
    0x222ce93: ret
    */
    throw "TODO: reconstruct 0x222ce90";
}
// XP2 pending 0x222cea0
void GameCore::Definition::DiplomaticStateAction::SetStateType(int32 stateType) {
    /* XP2 assembly
    0x222cea0: mov    DWORD PTR [rdi+0x20],esi
    0x222cea3: ret
    */
    throw "TODO: reconstruct 0x222cea0";
}
// XP2 pending 0x222ceb0
void GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) {
    /* XP2 assembly
    0x222ceb0: mov    al,BYTE PTR [rdi+0x38]
    0x222ceb3: add    sil,sil
    0x222ceb6: and    al,0xfd
    0x222ceb8: or     al,sil
    0x222cebb: mov    BYTE PTR [rdi+0x38],al
    0x222cebe: ret
    */
    throw "TODO: reconstruct 0x222ceb0";
}
// XP2 pending 0x21f35c0
void GameCore::Definition::DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    /* XP2 assembly
    0x21f35c0: push   r14
    0x21f35c2: push   rbx
    0x21f35c3: push   rax
    0x21f35c4: mov    rbx,rdi
    0x21f35c7: test   rsi,rsi
    0x21f35ca: je     21f35f6
    0x21f35cc: mov    r14,rsp
    0x21f35cf: mov    rdi,r14
    0x21f35d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f35d7: add    rbx,0x28
    0x21f35db: mov    rdi,rbx
    0x21f35de: mov    rsi,r14
    0x21f35e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f35e6: mov    rdi,rsp
    0x21f35e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f35ee: add    rsp,0x8
    0x21f35f2: pop    rbx
    0x21f35f3: pop    r14
    0x21f35f5: ret
    0x21f35f6: add    rbx,0x28
    0x21f35fa: mov    rdi,rbx
    0x21f35fd: add    rsp,0x8
    0x21f3601: pop    rbx
    0x21f3602: pop    r14
    0x21f3604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f3609: mov    rbx,rax
    0x21f360c: mov    rdi,rsp
    0x21f360f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f3614: mov    rdi,rbx
    0x21f3617: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f35c0";
}
// XP2 pending 0x208c500
int32 GameCore::Definition::DiplomaticStateAction::GetWorth() const {
    /* XP2 assembly
    0x208c500: mov    eax,DWORD PTR [rdi+0x24]
    0x208c503: ret
    */
    throw "TODO: reconstruct 0x208c500";
}
// XP2 pending 0x222cec0
void GameCore::Definition::DiplomaticStateAction::SetWorth(int32 worth) {
    /* XP2 assembly
    0x222cec0: mov    DWORD PTR [rdi+0x24],esi
    0x222cec3: ret
    */
    throw "TODO: reconstruct 0x222cec0";
}
// XP2 pending 0x228c980
void GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference) {
    /* XP2 assembly
    0x228c980: mov    QWORD PTR [rdi+0x40],rsi
    0x228c984: ret
    */
    throw "TODO: reconstruct 0x228c980";
}
// XP2 pending 0x2096be0
const GameCore::Definition::DiplomaticState * GameCore::Definition::DiplomaticStateAction::GetTransitionStateReference() const {
    /* XP2 assembly
    0x2096be0: mov    rax,QWORD PTR [rdi+0x48]
    0x2096be4: ret
    */
    throw "TODO: reconstruct 0x2096be0";
}
// XP2 pending 0x228c9b0
void GameCore::Definition::DiplomaticStateAction::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228c9b0: mov    QWORD PTR [rdi+0x48],rsi
    0x228c9b4: ret
    */
    throw "TODO: reconstruct 0x228c9b0";
}
// XP2 pending 0x231b8f0
void GameCore::Definition::DiplomaticStateAction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8f0: ret
    */
    throw "TODO: reconstruct 0x231b8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionCollectionBuilder
// XP2 pending 0x21f3620
GameCore::Definition::DiplomaticStateAction * GameCore::Definition::DiplomaticStateActionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3620: push   r14
    0x21f3622: push   rbx
    0x21f3623: push   rax
    0x21f3624: mov    rbx,rdi
    0x21f3627: mov    edi,0x50
    0x21f362c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3631: mov    r14,rax
    0x21f3634: xorps  xmm0,xmm0
    0x21f3637: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f363c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3641: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f3646: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f364b: movaps XMMWORD PTR [r14],xmm0
    0x21f364f: mov    rdi,r14
    0x21f3652: call   1fb1a60 <GameCore::Definition::DiplomaticStateAction::DiplomaticStateAction()@plt>
    0x21f3657: mov    rax,QWORD PTR [rbx]
    0x21f365a: xor    esi,esi
    0x21f365c: mov    rdi,rbx
    0x21f365f: call   QWORD PTR [rax+0xf8]
    0x21f3665: mov    rdi,r14
    0x21f3668: mov    esi,eax
    0x21f366a: call   1f8e5b0 <GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int)@plt>
    0x21f366f: mov    rax,QWORD PTR [rbx]
    0x21f3672: mov    esi,0x1
    0x21f3677: mov    rdi,rbx
    0x21f367a: call   QWORD PTR [rax+0xf0]
    0x21f3680: movzx  esi,al
    0x21f3683: mov    rdi,r14
    0x21f3686: call   1f928d0 <GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool)@plt>
    0x21f368b: mov    rax,QWORD PTR [rbx]
    0x21f368e: mov    esi,0x2
    0x21f3693: mov    rdi,rbx
    0x21f3696: call   QWORD PTR [rax+0xf8]
    0x21f369c: mov    rdi,r14
    0x21f369f: mov    esi,eax
    0x21f36a1: call   1f2dff0 <GameCore::Definition::DiplomaticStateAction::SetCost(int)@plt>
    0x21f36a6: mov    rax,QWORD PTR [rbx]
    0x21f36a9: mov    esi,0x3
    0x21f36ae: mov    rdi,rbx
    0x21f36b1: call   QWORD PTR [rax+0xf8]
    0x21f36b7: mov    rdi,r14
    0x21f36ba: mov    esi,eax
    0x21f36bc: call   1f55c50 <GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int)@plt>
    0x21f36c1: mov    rax,QWORD PTR [rbx]
    0x21f36c4: mov    esi,0x4
    0x21f36c9: mov    rdi,rbx
    0x21f36cc: call   QWORD PTR [rax+0xf8]
    0x21f36d2: mov    rdi,r14
    0x21f36d5: mov    esi,eax
    0x21f36d7: call   1f71a90 <GameCore::Definition::DiplomaticStateAction::SetStateType(int)@plt>
    0x21f36dc: mov    rax,QWORD PTR [rbx]
    0x21f36df: mov    esi,0x5
    0x21f36e4: mov    rdi,rbx
    0x21f36e7: call   QWORD PTR [rax+0xf0]
    0x21f36ed: movzx  esi,al
    0x21f36f0: mov    rdi,r14
    0x21f36f3: call   1fb30d0 <GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool)@plt>
    0x21f36f8: mov    rax,QWORD PTR [rbx]
    0x21f36fb: mov    esi,0x6
    0x21f3700: mov    rdi,rbx
    0x21f3703: call   QWORD PTR [rax+0xd0]
    0x21f3709: cmp    eax,0x5
    0x21f370c: jne    21f3715
    0x21f370e: xor    esi,esi
    0x21f3710: mov    rdi,r14
    0x21f3713: jmp    21f372c
    0x21f3715: mov    rax,QWORD PTR [rbx]
    0x21f3718: mov    esi,0x6
    0x21f371d: mov    rdi,rbx
    0x21f3720: call   QWORD PTR [rax+0xe8]
    0x21f3726: mov    rdi,r14
    0x21f3729: mov    rsi,rax
    0x21f372c: call   1ec0920 <GameCore::Definition::DiplomaticStateAction::SetTransitionToState(char const*)@plt>
    0x21f3731: mov    rax,QWORD PTR [rbx]
    0x21f3734: mov    esi,0x7
    0x21f3739: mov    rdi,rbx
    0x21f373c: call   QWORD PTR [rax+0xf8]
    0x21f3742: mov    rdi,r14
    0x21f3745: mov    esi,eax
    0x21f3747: call   1e9b2a0 <GameCore::Definition::DiplomaticStateAction::SetWorth(int)@plt>
    0x21f374c: mov    rax,r14
    0x21f374f: add    rsp,0x8
    0x21f3753: pop    rbx
    0x21f3754: pop    r14
    0x21f3756: ret
    0x21f3757: mov    rbx,rax
    0x21f375a: mov    rdi,r14
    0x21f375d: call   1e79f60 <operator delete(void*)@plt>
    0x21f3762: mov    rdi,rbx
    0x21f3765: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3620";
}
// XP2 pending 0x21f3770
const char * GameCore::Definition::DiplomaticStateActionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3770: lea    rax,[rip+0xc45b7c]        # 2e392f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x36d3>
    0x21f3777: ret
    */
    throw "TODO: reconstruct 0x21f3770";
}
// XP2 pending 0x21f3780
const char * GameCore::Definition::DiplomaticStateActionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3780: lea    rax,[rip+0xc45b98]        # 2e3931f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x36ff>
    0x21f3787: ret
    */
    throw "TODO: reconstruct 0x21f3780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder
// XP2 pending 0x228c940
const char * GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c940: lea    rax,[rip+0xbbcc70]        # 2e495b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13997>
    0x228c947: ret
    */
    throw "TODO: reconstruct 0x228c940";
}
// XP2 pending 0x228c970
void GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference) {
    /* XP2 assembly
    0x228c970: jmp    1f63560 <GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionReference(GameCore::Definition::DiplomaticAction const*)@plt>
    */
    throw "TODO: reconstruct 0x228c970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder
// XP2 pending 0x228c990
const char * GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c990: lea    rax,[rip+0xbbccdb]        # 2e49672 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13a52>
    0x228c997: ret
    */
    throw "TODO: reconstruct 0x228c990";
}
// XP2 pending 0x228c9a0
void GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228c9a0: jmp    1e62bc0 <GameCore::Definition::DiplomaticStateAction::SetTransitionStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    throw "TODO: reconstruct 0x228c9a0";
}
#endif // XP2 scaffold
