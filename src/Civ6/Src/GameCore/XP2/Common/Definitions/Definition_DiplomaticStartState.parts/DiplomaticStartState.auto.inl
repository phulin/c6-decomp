#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStartState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticStartState::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticState * DiplomaticStartState::GetDiplomaticStateReference() const { return m_DiplomaticStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    if (diplomaticStateType) {
        m_DiplomaticStateType = diplomaticStateType;
    } else {
        m_DiplomaticStateType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    if (opponentCivLevel) {
        m_OpponentCivLevel = opponentCivLevel;
    } else {
        m_OpponentCivLevel.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    if (playerCivLevel) {
        m_PlayerCivLevel = playerCivLevel;
    } else {
        m_PlayerCivLevel.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference) { m_DiplomaticStateReference = diplomaticStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference) { m_PlayerCivLevelReference = playerCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
