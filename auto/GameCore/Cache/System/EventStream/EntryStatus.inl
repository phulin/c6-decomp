#pragma once
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
namespace GameCore::Cache::System::EventStream {
inline EntryStatus::EntryStatus()
    : m_hType(0), m_uiAllocated(0), m_uiReserved(0), m_uiMaxAllocated(0), m_uiMaxReserved(0), m_uiNodeSize(0) {}
}
