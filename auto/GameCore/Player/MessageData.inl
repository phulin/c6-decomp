#pragma once
#include "GameCore/Player/MessageData.hpp"
namespace GameCore::Player {
inline MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}
}
