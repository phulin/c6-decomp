#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Notification {

struct Type {
    uint m_hType;
    uint m_hSubType;
    // XP2 declaration 0x242b880
    Type(uint hType);
    Type(uint, uint);
};

} // namespace GameCore::Reporting::Notification
