#pragma once
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
namespace GameCore::Cache::System::EventStream {
inline EntryStatus::EntryStatus()
    : m_hType(0), m_uiAllocated(0), m_uiReserved(0), m_uiMaxAllocated(0), m_uiMaxReserved(0), m_uiNodeSize(0) {}
}
