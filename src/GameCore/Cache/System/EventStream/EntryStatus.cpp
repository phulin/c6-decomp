#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x2706dc0
EntryStatus::EntryStatus() {
    m_hType = m_uiAllocated = m_uiReserved = m_uiMaxAllocated = m_uiMaxReserved = m_uiNodeSize = 0;
}

} // namespace GameCore::Cache::System::EventStream
