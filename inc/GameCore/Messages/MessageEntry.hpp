#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Messages {

struct MessageEntry {
    int m_iSender;
    uint m_uiTimestamp;
    eastl::vector<unsigned char, eastl::allocator> m_kData;
};

} // namespace GameCore::Messages
