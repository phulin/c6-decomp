#include "GameCore/Player/MessageData.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2abc6d0
MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}

// Linux XP2 RVA 0x2ab8bf0
AutoVariableString MessageData::toString() const {
    AutoVariableString text;
    text.sprintf("kudo=%s to %d, hidden = %s, hash= %d",
        (m_isKudo ? "true" : "false"), m_recipient, (m_isHiddenAgenda ? "true" : "false"),
        m_messageHash);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab13f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MessageData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
