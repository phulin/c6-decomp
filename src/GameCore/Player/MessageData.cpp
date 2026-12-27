#include "GameCore/Player/MessageData.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/MessageData.cpp.h"

namespace GameCore::Player {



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
