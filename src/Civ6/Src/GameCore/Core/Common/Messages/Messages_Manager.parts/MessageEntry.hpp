#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Messages {

struct MessageEntry {
    int m_iSender;
    uint m_uiTimestamp;
    eastl::vector<unsigned char, eastl::allocator> m_kData;
};

} // namespace GameCore::Messages
