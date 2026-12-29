#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include <cstring>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace Platform {

// Windows XP2 RVA 0x9931f0
IO_RESULT CloseFile(FileData& file) {
    if (!::CloseHandle(reinterpret_cast<HANDLE>(file.m_FileHandle))) return IO_FAILED;
    file.m_FileHandle = FILE_HANDLE(-1);
    file.m_Flags = 0;
    file.m_uiPos = 0;
    file.m_uiSize = 0;
    std::memset(file.m_UserData, 0, sizeof(file.m_UserData));
    return IO_OK;
}

// Windows XP2 RVA 0x993000
IO_RESULT OpenFile(const wchar_t* path, FileData& file) {
    if (file.m_FileHandle != FILE_HANDLE(-1)) return IO_FAILED;
    DWORD access = 0;
    if (file.m_Flags & IO_FLAG_READ) access |= GENERIC_READ;
    if (file.m_Flags & IO_FLAG_WRITE) access |= GENERIC_WRITE;
    if (!access) return IO_FAILED;
    const DWORD disposition = file.m_Flags & IO_FLAG_CREATE_ALWAYS ? CREATE_ALWAYS : OPEN_EXISTING;
    const DWORD hint = file.m_Flags & IO_FLAG_RANDOM_ACCESS ? FILE_FLAG_RANDOM_ACCESS : FILE_FLAG_SEQUENTIAL_SCAN;
    HANDLE handle = ::CreateFileW(path, access, file.m_ShareMode, nullptr, disposition,
                                  FILE_ATTRIBUTE_NORMAL | hint, nullptr);
    if (handle == INVALID_HANDLE_VALUE) return IO_FAILED;
    file.m_FileHandle = reinterpret_cast<FILE_HANDLE>(handle);
    LARGE_INTEGER size;
    if (!::GetFileSizeEx(handle, &size)) {
        CloseFile(file);
        return IO_FAILED;
    }
    file.m_uiSize = size.QuadPart;
    return IO_OK;
}

// Windows XP2 RVA 0x993260 and 0x9932f0
IO_RESULT ReadFileAt(FileData& file, size_t position, size_t bytes, MemoryBuffer& buffer) {
    const size_t offset = buffer.GetOffset();
    if (bytes > SIZE_MAX - offset || !buffer.GrowToFit(offset + bytes)) return IO_FAILED;
    OVERLAPPED request{};
    request.Offset = static_cast<DWORD>(position);
    request.OffsetHigh = static_cast<DWORD>(position >> 32);
    DWORD read = 0;
    if (!::ReadFile(reinterpret_cast<HANDLE>(file.m_FileHandle), buffer.GetBytes(), static_cast<DWORD>(bytes),
                    &read, &request) && ::GetLastError() != ERROR_HANDLE_EOF)
        return IO_FAILED;
    file.m_uiPos = position + read;
    buffer.SetOffset(offset + read);
    return IO_OK;
}

} // namespace Platform
