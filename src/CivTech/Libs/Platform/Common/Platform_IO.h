#pragma once

#include <cstddef>

namespace Platform {

enum IO_RESULT { IO_OK = 0, IO_FAILED = 1, };

enum IO_FLAGS { IO_FLAG_UNINITIALIZED = 0, IO_FLAG_READ = 1, IO_FLAG_WRITE = 2, IO_READ_WRITE_MASK = 3, IO_FLAG_CREATE_ALWAYS = 4, IO_FLAG_RANDOM_ACCESS = 8, IO_FLAG_AUTOCLOSE_ASYNC_FILE = 16, IO_FLAG_CONNECTED_STORAGE = 32, IO_FLAG_UNBUFFERED = 64, };

enum IO_FILE_SHARE_MODE { IO_FLAG_SHARE_NONE = 0, IO_FLAG_SHARE_READ = 1, IO_FLAG_SHARE_WRITE = 2, IO_FLAG_SHARE_DELETE = 4, };

} // namespace Platform

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Platform {

using FILE_HANDLE = uint64;

} // namespace Platform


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

inline FileData::FileData() : m_FileHandle(FILE_HANDLE(-1)), m_Flags(0), m_ShareMode(1), m_uiPos(0), m_uiSize(0) {}
}

#include "CivTech/Libs/Types/Types_IOPath.h"

namespace Platform {

class MemoryBuffer;
IO_RESULT OpenFile(const ::Types::IOPath*, FileData&);
IO_RESULT OpenFile(const char16_t*, FileData&);
IO_RESULT WriteCompleteFile(const char16_t*, const MemoryBuffer&);
IO_RESULT ReadFileAt(FileData&, std::size_t, std::size_t, void*, std::size_t*);
// Reads into the beginning of the buffer and advances its logical offset.
// The offset plus the requested byte count must fit in size_t.
IO_RESULT ReadFileAt(FileData&, std::size_t, std::size_t, MemoryBuffer&);
IO_RESULT CloseFile(FileData&);

} // namespace Platform
