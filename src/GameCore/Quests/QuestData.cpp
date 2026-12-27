#include "AutoVariableString.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "au/GameCore/Quests/QuestData.cpp.h"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData()
    : m_eState(QuestStates::INACTIVE), m_eClient(PlayerTypes::NO_PLAYER),
      m_eActor(PlayerTypes::NO_PLAYER), m_eType(QuestTypes::NO_QUEST), m_iID(-1),
      m_iTurnStarted(-1), m_iTurnCompleted(-1), m_iPrimaryParameter(-1), m_iSecondaryParameter(-1) {}

// Linux XP2 RVA 0x2c9aa80
AutoVariableString QuestData::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eState = %i, m_eClient = %i, m_eActor = %i, m_eType = %i, m_iID = %i, m_iTurnStarted = %i, m_iTurnCompleted = %i, m_iPrimaryParameter = %i, m_iSecondaryParameter = %i",
        m_eState, m_eClient, m_eActor, m_eType, m_iID, m_iTurnStarted, m_iTurnCompleted,
        m_iPrimaryParameter, m_iSecondaryParameter);
    return text;
}

} // namespace GameCore::Quests

// Linux XP2 RVA 0x2c9ab10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Quests::QuestData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
