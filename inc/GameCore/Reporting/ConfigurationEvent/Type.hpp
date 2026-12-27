#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

struct Type {
    uint m_hType;
    uint m_hSubType;
    Type(uint);
    // XP2 declaration 0x263d870
    Type(uint hType, uint hSubType);
};

} // namespace GameCore::Reporting::ConfigurationEvent
