#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace Platform {

// Windows XP2 RVA 0x9931f0
IO_RESULT CloseFile(FileData& file) {
    IO_RESULT result = IO_OK;
    if (!::CloseHandle(reinterpret_cast<HANDLE>(file.m_FileHandle))) result = IO_FAILED;
    else {
        file.m_FileHandle = FILE_HANDLE(-1);
        file.m_Flags = 0;
        file.m_uiPos = 0;
        file.m_uiSize = 0;
        Platform::memclear_local(file.m_UserData, sizeof(file.m_UserData));
    }
    return result;
}

// Windows XP2 RVA 0x993000
template<class Char, class Create>
IO_RESULT OpenFileImpl(const Char* path, FileData& file, Create create) {
    if (file.m_FileHandle != FILE_HANDLE(-1)) return IO_FAILED;
    const DWORD disposition = file.m_Flags & IO_FLAG_CREATE_ALWAYS ? CREATE_ALWAYS : OPEN_EXISTING;
    const DWORD attributes = file.m_Flags & IO_FLAG_RANDOM_ACCESS
        ? FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS : FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN;
    DWORD access;
    switch (file.m_Flags & IO_READ_WRITE_MASK) {
    case IO_FLAG_READ: access = GENERIC_READ; break;
    case IO_FLAG_WRITE: access = GENERIC_WRITE; break;
    case IO_READ_WRITE_MASK: access = GENERIC_READ | GENERIC_WRITE; break;
    default: return IO_FAILED;
    }
    HANDLE handle = create(path, access, file.m_ShareMode, nullptr, disposition,
                           attributes, nullptr);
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

IO_RESULT OpenFile(const wchar_t* path, FileData& file) {
    return OpenFileImpl(path, file, ::CreateFileW);
}

// Windows XP2 RVA 0x993250
IO_RESULT OpenFile(const char16_t* path, FileData& file) {
    return OpenFileImpl(reinterpret_cast<const wchar_t*>(path), file, ::CreateFileW);
}

// Windows XP2 RVA 0x9932f0
IO_RESULT ReadFileAt(FileData& file, size_t position, size_t bytes, void* buffer, size_t* bytesRead) {
    const auto handle = reinterpret_cast<HANDLE>(file.m_FileHandle);
    OVERLAPPED request;
    Platform::memset(&request, 0, sizeof(request));
    request.Offset = static_cast<DWORD>(position);
    request.OffsetHigh = static_cast<DWORD>(position >> 32);
    DWORD read = 0;
    if (!::ReadFile(handle, buffer, static_cast<DWORD>(bytes), &read, &request)
        && ::GetLastError() != ERROR_HANDLE_EOF)
        return IO_FAILED;
    file.m_uiPos = position + read;
    if (bytesRead) *bytesRead = read;
    return IO_OK;
}

// Windows XP2 RVA 0x993260
IO_RESULT ReadFileAt(FileData& file, size_t position, size_t bytes, MemoryBuffer& buffer) {
    const size_t offset = buffer.GetOffset();
    if (!buffer.GrowToFit(offset + bytes)) return IO_FAILED;
    size_t read = 0;
    if (ReadFileAt(file, position, bytes, buffer.GetBytes(), &read) == IO_FAILED) return IO_FAILED;
    buffer.SetOffset(offset + read);
    return IO_OK;
}

// Windows XP2 RVA 0x9930c0
template<class Char>
IO_RESULT WriteCompleteFileImpl(const Char* path, const MemoryBuffer& buffer) {
    FileData file;
    file.m_Flags = IO_FLAG_WRITE | IO_FLAG_CREATE_ALWAYS;
    if (OpenFile(path, file) == IO_FAILED) return IO_FAILED;

    const byte* data = buffer.GetBytes();
    const size_t bytes = buffer.GetOffset();
    const auto handle = reinterpret_cast<HANDLE>(file.m_FileHandle);
    OVERLAPPED request;
    Platform::memset(&request, 0, sizeof(request));
    request.Offset = 0;
    request.OffsetHigh = 0;
    DWORD written = 0;
    IO_RESULT result = IO_FAILED;
    if (::WriteFile(handle, data, static_cast<DWORD>(bytes), &written, &request)) {
        file.m_uiPos = written;
        if (file.m_uiPos > file.m_uiSize) file.m_uiSize = file.m_uiPos;
        result = IO_OK;
    }
    CloseFile(file);
    return result;
}

// Windows XP2 RVA 0x9933a0
IO_RESULT WriteCompleteFile(const char16_t* path, const MemoryBuffer& buffer) {
    return WriteCompleteFileImpl(path, buffer);
}

} // namespace Platform
