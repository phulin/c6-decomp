#pragma once
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
namespace GameCore::Messages {
inline uint BaseMessage::GetHash() {
    return m_msgHash;
}
}
