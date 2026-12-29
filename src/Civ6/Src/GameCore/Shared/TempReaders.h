#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform { class Allocator; }

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

namespace GameCore {

class UTF8TextReader {
    ::Platform::HeapAllocator<19, 0> m_kDefaultAllocator;
    ::Platform::MemoryBuffer m_kMemoryBuffer;
    size_t m_nFileSize;
    bool m_bIsOpen;
public:
    UTF8TextReader();
    // XP2 declaration 0x2d32630
    UTF8TextReader(::Platform::Allocator & kAllocator);
    // XP2 declaration 0x2d32670
    bool Open(const ::Types::IOPath * szFilename);
    size_t GetSizeInBytes() const;
    // XP2 declaration 0x2d32890
    void Close();
    bool IsOpen() const;
    // XP2 declaration 0x2d327c0
    char * GetText();
};

} // namespace GameCore

#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"

namespace GameCore {

// Linux XP2 RVA 0x2d32630
inline UTF8TextReader::UTF8TextReader(Platform::Allocator & kAllocator)
    : m_kMemoryBuffer(&kAllocator, 0), m_nFileSize(0), m_bIsOpen(false) {}

} // namespace GameCore

namespace GameCore {
inline char* UTF8TextReader::GetText() {
    return reinterpret_cast<char*>(m_kMemoryBuffer.GetBytes() + m_kMemoryBuffer.GetOffset());
}
}
namespace GameCore {
inline void UTF8TextReader::Close() {
    m_nFileSize = 0;
    m_bIsOpen = false;
}
}
