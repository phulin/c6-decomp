#pragma once
#include "Civ6/Src/GameCore/Shared/TempReaders.h"
#include "Civ6/Src/GameCore/Shared/TempReaders.parts/UTF8TextReader.inl"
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
