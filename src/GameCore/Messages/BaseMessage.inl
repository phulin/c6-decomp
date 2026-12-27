#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21360
inline BaseMessage::BaseMessage(uint hash, const char* name)
    : m_msgHash(hash), m_msgName(name) {}


} // namespace GameCore::Messages
