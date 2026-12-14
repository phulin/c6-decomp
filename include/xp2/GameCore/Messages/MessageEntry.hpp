#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Messages {

class MessageEntry {
public:
    // XP2 declaration 0x2d25470
    ~MessageEntry();
private:
    int m_iSender;  // 0x0
    unsigned int m_uiTimestamp;  // 0x4
    xp2::Type<"eastl::vector<unsigned char, eastl::allocator>"> m_kData;  // 0x8
};

} // namespace xp2::GameCore::Messages
