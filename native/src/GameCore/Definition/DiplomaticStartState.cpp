#include "String/BasicT.inl"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

// Linux XP2 RVA 0x222c6d0
void GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228b080
int32 GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22bf3d0
void GameCore::Definition::DiplomaticStartState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096e60
const GameCore::Definition::CivilizationLevel * DiplomaticStartState::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }

// Linux XP2 RVA 0x2096e70
const GameCore::Definition::DiplomaticState * DiplomaticStartState::GetDiplomaticStateReference() const { return m_DiplomaticStateReference; }

// Linux XP2 RVA 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    if (diplomaticStateType) {
        m_DiplomaticStateType = diplomaticStateType;
    } else {
        m_DiplomaticStateType.Empty();
    }
}

// Linux XP2 RVA 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    if (opponentCivLevel) {
        m_OpponentCivLevel = opponentCivLevel;
    } else {
        m_OpponentCivLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    if (playerCivLevel) {
        m_PlayerCivLevel = playerCivLevel;
    } else {
        m_PlayerCivLevel.Empty();
    }
}

// Linux XP2 RVA 0x228c130
void DiplomaticStartState::SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference) { m_DiplomaticStateReference = diplomaticStateReference; }

// Linux XP2 RVA 0x228c1b0
void DiplomaticStartState::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }

// Linux XP2 RVA 0x228c1e0
void DiplomaticStartState::SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference) { m_PlayerCivLevelReference = playerCivLevelReference; }

// Linux XP2 RVA 0x231b8a0
void DiplomaticStartState::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222c650
DiplomaticStartState::DiplomaticStartState() = default;

// Linux XP2 RVA 0x227a7e0
// Linux XP2 RVA 0x227a820
DiplomaticStartState::~DiplomaticStartState() = default;

} // namespace GameCore::Definition
