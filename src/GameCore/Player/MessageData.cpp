#include "GameCore/Player/MessageData.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2abc6d0
MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}

} // namespace GameCore::Player
