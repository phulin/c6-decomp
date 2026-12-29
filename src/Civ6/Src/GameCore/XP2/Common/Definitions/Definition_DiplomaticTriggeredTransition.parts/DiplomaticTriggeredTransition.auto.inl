#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::DiplomaticTriggeredTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticTriggeredTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticState * DiplomaticTriggeredTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticTrigger * DiplomaticTriggeredTransition::GetTriggerReference() const { return m_TriggerReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetCivLevelReference() const { return m_CivLevelReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetCivilizationLevel(const char * civilizationLevel) {
    if (civilizationLevel) {
        m_CivilizationLevel = civilizationLevel;
    } else {
        m_CivilizationLevel.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(const char * opponentCivilizationLevel) {
    if (opponentCivilizationLevel) {
        m_OpponentCivilizationLevel = opponentCivilizationLevel;
    } else {
        m_OpponentCivilizationLevel.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
    } else {
        m_TriggerType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference) { m_CivLevelReference = civLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference) { m_TriggerReference = triggerReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
