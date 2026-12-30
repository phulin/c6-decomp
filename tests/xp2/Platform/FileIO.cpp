#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"

#include <cassert>
#include <cstdio>
#include <cstring>

int main() {
    using namespace Platform;
    const char16_t* path = u"input.bin";
    byte storage[8] = {};
    MemoryBuffer buffer(storage, sizeof(storage));
    buffer.Append("abcdef", 6);
    assert(WriteCompleteFile(path, buffer) == IO_OK);

    FileData file;
    assert(OpenFile(path, file) == IO_FAILED);
    file.m_Flags = IO_FLAG_READ | IO_FLAG_RANDOM_ACCESS;
    assert(OpenFile(path, file) == IO_OK && file.m_uiSize == 6);
    assert(OpenFile(path, file) == IO_FAILED);
    size_t read = 0;
    byte tail[4] = {};
    assert(ReadFileAt(file, 4, 4, tail, &read) == IO_OK);
    assert(read == 2 && file.m_uiPos == 6 && !std::memcmp(tail, "ef", 2));
    assert(ReadFileAt(file, 8, 4, tail, &read) == IO_OK);
    assert(!read && file.m_uiPos == 8);
    assert(ReadFileAt(file, 1, 1, tail, nullptr) == IO_OK && tail[0] == 'b');
    assert(ReadFileAt(file, 1, 3, buffer) == IO_FAILED && file.m_uiPos == 2);
    assert(ReadFileAt(file, 3, 2, buffer) == IO_OK);
    assert(buffer.GetOffset() == 8 && !std::memcmp(storage, "decdef", 6));
    file.m_UserData[0] = 1;
    file.m_UserData[1] = 2;
    assert(CloseFile(file) == IO_OK && file.m_FileHandle == FILE_HANDLE(-1));
    assert(!file.m_Flags && !file.m_uiSize && !file.m_uiPos);
    assert(!file.m_UserData[0] && !file.m_UserData[1]);
    FileData invalid;
    invalid.m_FileHandle = 0;
    assert(CloseFile(invalid) == IO_FAILED && invalid.m_FileHandle == 0);

    buffer.SetOffset(2);
    assert(WriteCompleteFile(path, buffer) == IO_OK);
    file.m_Flags = IO_READ_WRITE_MASK;
    assert(OpenFile(L"input.bin", file) == IO_OK && file.m_uiSize == 2);
    assert(CloseFile(file) == IO_OK);
    assert(std::remove("input.bin") == 0);
    file.m_Flags = IO_FLAG_READ;
    assert(OpenFile(path, file) == IO_FAILED);
}
