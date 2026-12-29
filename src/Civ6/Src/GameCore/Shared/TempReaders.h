#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform { class Allocator; }

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include <cstring>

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

// Linux XP2 RVA 0x2d32630
inline UTF8TextReader::UTF8TextReader(Platform::Allocator & kAllocator)
    : m_kMemoryBuffer(&kAllocator, 0), m_nFileSize(0), m_bIsOpen(false) {}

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

namespace GameCore {

// Linux XP2 RVA 0x2d32670
inline bool UTF8TextReader::Open(const ::Types::IOPath* szFilename) {
    Close();
    Platform::FileData file;
    file.m_Flags |= Platform::IO_FLAG_READ;
    if (Platform::OpenFile(szFilename, file) != Platform::IO_OK) return false;
    if (file.m_uiSize > 0) {
        m_kMemoryBuffer.SetOffset(0);
        m_kMemoryBuffer.GrowToFit(file.m_uiSize + 1);
        do {
            Platform::ReadFileAt(file, file.m_uiPos, file.m_uiSize - m_kMemoryBuffer.GetOffset(), m_kMemoryBuffer);
        } while (m_kMemoryBuffer.GetOffset() < file.m_uiSize);
        Platform::CloseFile(file);
        m_kMemoryBuffer.AppendZeros(1);
        m_nFileSize = m_kMemoryBuffer.GetOffset();
        m_bIsOpen = true;
        m_kMemoryBuffer.SetOffset(0);
        if (m_nFileSize > 3) {
            if (std::memcmp(m_kMemoryBuffer.GetBytes(), "\xef\xbb\xbf", 3) == 0)
                m_kMemoryBuffer.SetOffset(3);
        }
    } else {
        m_nFileSize = 0;
        m_bIsOpen = true;
    }
    return true;
}

} // namespace GameCore
