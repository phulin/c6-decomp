#pragma once
#include "GameCore/Messages/BaseMessage.hpp"
namespace GameCore::Messages {
inline uint BaseMessage::GetHash() {
    return m_msgHash;
}
}
