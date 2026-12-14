#include "xp2/GameCore/Definition/DiplomaticStartState.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2096e60
const GameCore::Definition::CivilizationLevel * DiplomaticStartState::GetOpponentCivLevelReference() const {
    /* XP2 assembly
    0x2096e60: mov    rax,QWORD PTR [rdi+0x38]
    0x2096e64: ret
    */
    xp2::unimplemented(0x2096e60);
}

// XP2 pending 0x2096e70
const GameCore::Definition::DiplomaticState * DiplomaticStartState::GetDiplomaticStateReference() const {
    /* XP2 assembly
    0x2096e70: mov    rax,QWORD PTR [rdi+0x30]
    0x2096e74: ret
    */
    xp2::unimplemented(0x2096e70);
}

// XP2 pending 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    /* XP2 assembly
    0x21f32b0: add    rdi,0x18
    0x21f32b4: test   rsi,rsi
    0x21f32b7: je     21f32be
    0x21f32b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32b0);
}

// XP2 pending 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    /* XP2 assembly
    0x21f32d0: add    rdi,0x20
    0x21f32d4: test   rsi,rsi
    0x21f32d7: je     21f32de
    0x21f32d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32d0);
}

// XP2 pending 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    /* XP2 assembly
    0x21f32f0: add    rdi,0x28
    0x21f32f4: test   rsi,rsi
    0x21f32f7: je     21f32fe
    0x21f32f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32f0);
}

// XP2 pending 0x222c650
DiplomaticStartState::DiplomaticStartState() {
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
    xp2::unimplemented(0x222c650);
}

// XP2 pending 0x222c6d0
void DiplomaticStartState::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222c6d0: mov    DWORD PTR [rdi+0x10],esi
    0x222c6d3: ret
    */
    xp2::unimplemented(0x222c6d0);
}

// XP2 pending 0x227a7e0
// XP2 pending 0x227a820
DiplomaticStartState::~DiplomaticStartState() {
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
    /* XP2 assembly
    0x227a820: push   rbx
    0x227a821: mov    rbx,rdi
    0x227a824: call   1f9fe80 <GameCore::Definition::DiplomaticStartState::~DiplomaticStartState()@plt>
    0x227a829: mov    rdi,rbx
    0x227a82c: pop    rbx
    0x227a82d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a7e0);
}

// XP2 pending 0x228b080
int32_t DiplomaticStartState::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b080: mov    eax,DWORD PTR [rdi+0x10]
    0x228b083: ret
    */
    xp2::unimplemented(0x228b080);
}

// XP2 pending 0x228c130
void DiplomaticStartState::SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference) {
    /* XP2 assembly
    0x228c130: mov    QWORD PTR [rdi+0x30],rsi
    0x228c134: ret
    */
    xp2::unimplemented(0x228c130);
}

// XP2 pending 0x228c1b0
void DiplomaticStartState::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228c1b0: mov    QWORD PTR [rdi+0x38],rsi
    0x228c1b4: ret
    */
    xp2::unimplemented(0x228c1b0);
}

// XP2 pending 0x228c1e0
void DiplomaticStartState::SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference) {
    /* XP2 assembly
    0x228c1e0: mov    QWORD PTR [rdi+0x40],rsi
    0x228c1e4: ret
    */
    xp2::unimplemented(0x228c1e0);
}

// XP2 pending 0x22bf3d0
void DiplomaticStartState::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bf3d0: mov    DWORD PTR [rdi+0x14],esi
    0x22bf3d3: ret
    */
    xp2::unimplemented(0x22bf3d0);
}

// XP2 pending 0x231b8a0
void DiplomaticStartState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8a0: ret
    */
    xp2::unimplemented(0x231b8a0);
}

} // namespace xp2::GameCore::Definition
