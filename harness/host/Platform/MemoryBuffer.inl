#pragma once

#include "Platform/MemoryBuffer.hpp"

namespace Platform {

inline const byte* MemoryBuffer::GetBytes() const { return m_pBytes; }
inline byte* MemoryBuffer::GetBytes() { return m_pBytes; }
inline size_t MemoryBuffer::GetOffset() const { return m_nOffset; }
inline size_t MemoryBuffer::GetCapacity() const { return m_nCapacity; }
inline Allocator* MemoryBuffer::GetAllocator() const { return m_pAlloc; }
inline void MemoryBuffer::SetOffset(size_t offset) { m_nOffset = offset; }

} // namespace Platform
