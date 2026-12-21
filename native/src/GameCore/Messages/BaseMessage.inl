#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21360
inline BaseMessage::BaseMessage(uint hash, const char* name)
    : m_msgHash(hash), m_msgName(name) {}

// Linux XP2 RVA 0x203bd50
// Linux XP2 RVA 0x2d21450
inline BaseMessage::~BaseMessage() = default;

} // namespace GameCore::Messages
