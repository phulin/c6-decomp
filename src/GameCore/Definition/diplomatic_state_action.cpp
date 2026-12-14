#include "GameCore/Definition/diplomatic_state_action.hpp"

namespace GameCore::Definition {

// XP2 pending 0x208c4e0
int32_t DiplomaticStateAction::GetCost() const {
    /* XP2 assembly
    0x208c4e0: mov    eax,DWORD PTR [rdi+0x18]
    0x208c4e3: ret
    */
    ::xp2::unimplemented(0x208c4e0);
}

// XP2 pending 0x208c500
int32_t DiplomaticStateAction::GetWorth() const {
    /* XP2 assembly
    0x208c500: mov    eax,DWORD PTR [rdi+0x24]
    0x208c503: ret
    */
    ::xp2::unimplemented(0x208c500);
}

// XP2 pending 0x2096bd0
bool DiplomaticStateAction::IsAiAllowed() const {
    /* XP2 assembly
    0x2096bd0: mov    al,BYTE PTR [rdi+0x38]
    0x2096bd3: and    al,0x1
    0x2096bd5: ret
    */
    ::xp2::unimplemented(0x2096bd0);
}

// XP2 pending 0x2096be0
const GameCore::Definition::DiplomaticState * DiplomaticStateAction::GetTransitionStateReference() const {
    /* XP2 assembly
    0x2096be0: mov    rax,QWORD PTR [rdi+0x48]
    0x2096be4: ret
    */
    ::xp2::unimplemented(0x2096be0);
}

// XP2 pending 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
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
    ::xp2::unimplemented(0x21f35c0);
}

// XP2 pending 0x222ce20
void DiplomaticStateAction::Construct() {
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
    ::xp2::unimplemented(0x222ce20);
}

// XP2 pending 0x222ce60
void DiplomaticStateAction::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222ce60: mov    DWORD PTR [rdi+0x10],esi
    0x222ce63: ret
    */
    ::xp2::unimplemented(0x222ce60);
}

// XP2 pending 0x222ce70
void DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) {
    /* XP2 assembly
    0x222ce70: mov    al,BYTE PTR [rdi+0x38]
    0x222ce73: and    al,0xfe
    0x222ce75: or     al,sil
    0x222ce78: mov    BYTE PTR [rdi+0x38],al
    0x222ce7b: ret
    */
    ::xp2::unimplemented(0x222ce70);
}

// XP2 pending 0x222ce80
void DiplomaticStateAction::SetCost(int32_t cost) {
    /* XP2 assembly
    0x222ce80: mov    DWORD PTR [rdi+0x18],esi
    0x222ce83: ret
    */
    ::xp2::unimplemented(0x222ce80);
}

// XP2 pending 0x222ce90
void DiplomaticStateAction::SetDiplomaticActionType(int32_t diplomaticActionType) {
    /* XP2 assembly
    0x222ce90: mov    DWORD PTR [rdi+0x1c],esi
    0x222ce93: ret
    */
    ::xp2::unimplemented(0x222ce90);
}

// XP2 pending 0x222cea0
void DiplomaticStateAction::SetStateType(int32_t stateType) {
    /* XP2 assembly
    0x222cea0: mov    DWORD PTR [rdi+0x20],esi
    0x222cea3: ret
    */
    ::xp2::unimplemented(0x222cea0);
}

// XP2 pending 0x222ceb0
void DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) {
    /* XP2 assembly
    0x222ceb0: mov    al,BYTE PTR [rdi+0x38]
    0x222ceb3: add    sil,sil
    0x222ceb6: and    al,0xfd
    0x222ceb8: or     al,sil
    0x222cebb: mov    BYTE PTR [rdi+0x38],al
    0x222cebe: ret
    */
    ::xp2::unimplemented(0x222ceb0);
}

// XP2 pending 0x222cec0
void DiplomaticStateAction::SetWorth(int32_t worth) {
    /* XP2 assembly
    0x222cec0: mov    DWORD PTR [rdi+0x24],esi
    0x222cec3: ret
    */
    ::xp2::unimplemented(0x222cec0);
}

// XP2 pending 0x227a930
// XP2 pending 0x227a960
void DiplomaticStateAction::Destruct() {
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
    /* XP2 assembly
    0x227a960: push   rbx
    0x227a961: mov    rbx,rdi
    0x227a964: call   1f81ab0 <GameCore::Definition::DiplomaticStateAction::~DiplomaticStateAction()@plt>
    0x227a969: mov    rdi,rbx
    0x227a96c: pop    rbx
    0x227a96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a930);
}

// XP2 pending 0x228c2b0
int32_t DiplomaticStateAction::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c2b0: mov    eax,DWORD PTR [rdi+0x10]
    0x228c2b3: ret
    */
    ::xp2::unimplemented(0x228c2b0);
}

// XP2 pending 0x228c980
void DiplomaticStateAction::SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference) {
    /* XP2 assembly
    0x228c980: mov    QWORD PTR [rdi+0x40],rsi
    0x228c984: ret
    */
    ::xp2::unimplemented(0x228c980);
}

// XP2 pending 0x228c9b0
void DiplomaticStateAction::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228c9b0: mov    QWORD PTR [rdi+0x48],rsi
    0x228c9b4: ret
    */
    ::xp2::unimplemented(0x228c9b0);
}

// XP2 pending 0x22bfee0
void DiplomaticStateAction::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bfee0: mov    DWORD PTR [rdi+0x14],esi
    0x22bfee3: ret
    */
    ::xp2::unimplemented(0x22bfee0);
}

// XP2 pending 0x231b8f0
void DiplomaticStateAction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8f0: ret
    */
    ::xp2::unimplemented(0x231b8f0);
}

} // namespace GameCore::Definition
