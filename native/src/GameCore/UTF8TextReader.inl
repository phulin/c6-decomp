#pragma once

#include "GameCore/UTF8TextReader.hpp"
#include "Platform/HeapAllocator.inl"

namespace GameCore {

// Linux XP2 RVA 0x2d32630
inline UTF8TextReader::UTF8TextReader(Platform::Allocator & kAllocator)
    : m_kMemoryBuffer(&kAllocator, 0), m_nFileSize(0), m_bIsOpen(false) {}

} // namespace GameCore
