#pragma once
#include "GameCore/UTF8TextReader.hpp"
#include "GameCore/UTF8TextReader.inl"
namespace GameCore {
inline char* UTF8TextReader::GetText() {
    return reinterpret_cast<char*>(m_kMemoryBuffer.GetBytes() + m_kMemoryBuffer.GetOffset());
}
}
