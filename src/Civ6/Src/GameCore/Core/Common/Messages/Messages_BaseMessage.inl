#pragma once

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
namespace GameCore::Messages {
inline uint BaseMessage::GetHash() {
    return m_msgHash;
}
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21360
inline BaseMessage::BaseMessage(uint hash, const char* name)
    : m_msgHash(hash), m_msgName(name) {}

} // namespace GameCore::Messages
