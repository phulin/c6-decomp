#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::Player {
inline MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString MessageData::toString() const {
    AutoVariableString text;
    text.sprintf("kudo=%s to %d, hidden = %s, hash= %d",
        (m_isKudo ? "true" : "false"), m_recipient, (m_isHiddenAgenda ? "true" : "false"),
        m_messageHash);
    return text;
}
}
