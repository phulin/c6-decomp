#pragma once
#include "GameCore/Quests/QuestData.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Quests {
inline AutoVariableString QuestData::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eState = %i, m_eClient = %i, m_eActor = %i, m_eType = %i, m_iID = %i, m_iTurnStarted = %i, m_iTurnCompleted = %i, m_iPrimaryParameter = %i, m_iSecondaryParameter = %i",
        m_eState, m_eClient, m_eActor, m_eType, m_iID, m_iTurnStarted, m_iTurnCompleted,
        m_iPrimaryParameter, m_iSecondaryParameter);
    return text;
}
}
