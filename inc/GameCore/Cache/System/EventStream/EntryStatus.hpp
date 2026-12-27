#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Cache::System::EventStream {

struct EntryStatus {
    uint m_hType;
    uint m_uiAllocated;
    uint m_uiReserved;
    uint m_uiMaxAllocated;
    uint m_uiMaxReserved;
    uint m_uiNodeSize;
    // XP2 declaration 0x2706dc0
    EntryStatus();
};

} // namespace GameCore::Cache::System::EventStream
