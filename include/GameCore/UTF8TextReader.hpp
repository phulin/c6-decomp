#pragma once

#include "Platform/Allocator.hpp"
#include "Platform/MemoryBuffer.hpp"
#include "XP2/Types.hpp"

namespace GameCore {

class UTF8TextReader {
public:
    // XP2 declaration 0x2d32630
    UTF8TextReader(Platform::Allocator & kAllocator);
    // XP2 declaration 0x2d32670
    bool Open(const ::Types::IOPath * szFilename);
    // XP2 declaration 0x2d327c0
    char * GetText();
    // XP2 declaration 0x2d32890
    void Close();
    // XP2 declaration 0x2d737c0
    ~UTF8TextReader();
private:
    Platform::HeapAllocator<19, 0> m_kDefaultAllocator;  // 0x0
    Platform::MemoryBuffer m_kMemoryBuffer;  // 0x8
    size_t m_nFileSize;  // 0x28
    bool m_bIsOpen;  // 0x30
};

} // namespace GameCore
