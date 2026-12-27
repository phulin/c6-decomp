#pragma once

#include "Libraries.hpp"

#include "Platform/FILE_HANDLE.hpp"
#include "uint.hpp"
#include "uint64.hpp"

namespace Platform {

struct FileData {
    ::Platform::FILE_HANDLE m_FileHandle;
    uint m_Flags;
    uint m_ShareMode;
    size_t m_uiPos;
    size_t m_uiSize;
    uint64 m_UserData[2];
    // XP2 declaration 0x2d328a0
    FileData();
};

} // namespace Platform
