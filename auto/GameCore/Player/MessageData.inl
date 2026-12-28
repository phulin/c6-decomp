#pragma once
#include "GameCore/Player/MessageData.hpp"
namespace GameCore::Player {
inline MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString MessageData::toString() const {
    AutoVariableString text;
    text.sprintf("kudo=%s to %d, hidden = %s, hash= %d",
        (m_isKudo ? "true" : "false"), m_recipient, (m_isHiddenAgenda ? "true" : "false"),
        m_messageHash);
    return text;
}
}
