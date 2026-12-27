#pragma once
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
namespace GameCore::Cache::System::EventStream {
inline EntryStatus::EntryStatus() {
    m_hType = m_uiAllocated = m_uiReserved = m_uiMaxAllocated = m_uiMaxReserved = m_uiNodeSize = 0;
}
}
