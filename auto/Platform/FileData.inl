#pragma once
#include "Platform/FileData.hpp"
namespace Platform {
inline FileData::FileData() : m_FileHandle(FILE_HANDLE(-1)), m_Flags(0), m_ShareMode(1), m_uiPos(0), m_uiSize(0) {}
}
