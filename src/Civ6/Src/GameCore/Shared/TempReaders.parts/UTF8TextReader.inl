#pragma once

#include "Civ6/Src/GameCore/Shared/TempReaders.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"

namespace GameCore {

// Linux XP2 RVA 0x2d32630
inline UTF8TextReader::UTF8TextReader(Platform::Allocator & kAllocator)
    : m_kMemoryBuffer(&kAllocator, 0), m_nFileSize(0), m_bIsOpen(false) {}

} // namespace GameCore
