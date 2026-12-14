#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::System::EventStream {

class EntryStatus {
public:
    // XP2 declaration 0x2706dc0
    EntryStatus();
private:
    unsigned int m_hType;  // 0x0
    unsigned int m_uiAllocated;  // 0x4
    unsigned int m_uiReserved;  // 0x8
    unsigned int m_uiMaxAllocated;  // 0xc
    unsigned int m_uiMaxReserved;  // 0x10
    unsigned int m_uiNodeSize;  // 0x14
};

} // namespace xp2::GameCore::Cache::System::EventStream
