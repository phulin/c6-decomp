#include "Civ6/Src/GameCore/Shared/TempReaders.parts/UTF8TextReader.inl"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "au/GameCore/UTF8TextReader.cpp.h"

#include <cstring>

namespace Platform {

IO_RESULT OpenFile(const Types::IOPath*, FileData&);
IO_RESULT ReadFileAt(FileData&, std::size_t, std::size_t, MemoryBuffer&);
IO_RESULT CloseFile(FileData&);

} // namespace Platform

namespace GameCore {

// Linux XP2 RVA 0x2d32670
bool UTF8TextReader::Open(const Types::IOPath* szFilename) {
    Close();
    Platform::FileData file;
    file.m_Flags |= 1;
    if (Platform::OpenFile(szFilename, file) != Platform::IO_RESULT(0)) return false;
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
