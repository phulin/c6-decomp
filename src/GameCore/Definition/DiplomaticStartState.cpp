#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char* diplomaticStateType) {
    m_DiplomaticStateType = diplomaticStateType ? diplomaticStateType : "";
}

// Linux XP2 RVA 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char* opponentCivLevel) {
    m_OpponentCivLevel = opponentCivLevel ? opponentCivLevel : "";
}

// Linux XP2 RVA 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char* playerCivLevel) {
    m_PlayerCivLevel = playerCivLevel ? playerCivLevel : "";
}

// Linux XP2 RVA 0x222c650
DiplomaticStartState::DiplomaticStartState() = default;

// Linux XP2 RVA 0x227a7e0
// Linux XP2 RVA 0x227a820
DiplomaticStartState::~DiplomaticStartState() = default;

// XP2 pending 0x231b8a0
void DiplomaticStartState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8a0: ret
    */
    xp2::unimplemented(0x231b8a0);
}

} // namespace GameCore::Definition
