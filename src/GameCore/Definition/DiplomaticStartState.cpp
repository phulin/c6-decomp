#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x222c650
DiplomaticStartState::DiplomaticStartState() = default;

// XP2 pending 0x222c6d0
void DiplomaticStartState::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222c6d0: mov    DWORD PTR [rdi+0x10],esi
    0x222c6d3: ret
    */
    xp2::unimplemented(0x222c6d0);
}

// Linux XP2 RVA 0x227a7e0
// Linux XP2 RVA 0x227a820
DiplomaticStartState::~DiplomaticStartState() = default;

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

} // namespace GameCore::Definition
