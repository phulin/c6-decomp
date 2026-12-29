#include "Civ6/Src/GameCore/Shared/DatabaseLoader.h"
#include "Civ6/Src/GameCore/Shared/TempReaders.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/inc/value_type.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.inl"
#include <cstring>

namespace Path {
void GetFileExtension(const wchar_t*, wchar_t*, std::size_t);
void GetFileName(const wchar_t*, wchar_t*, std::size_t);
} // namespace Path

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d32300
DatabaseLoader::DatabaseLoader(::Database::IDatabaseConnection1 & connection,
                               ::Platform::Allocator & textAllocator)
    : m_Connection(connection), m_QueryCache(connection), m_XMLSerializer(connection, true),
      m_TextReader(textAllocator) {}

// Linux XP2 RVA 0x2d32380
bool DatabaseLoader::LoadDatabaseFile(const ::Types::IOPath* path) {
    String::Buffer<260, String::WIDE_CHAR> extension;
    Path::GetFileExtension(path, extension.GetBufferWriter(), extension.GetBufferSize());
    if (extension.CompareNoCase(L".xml") == 0) return LoadDatabaseXML(path);
    if (extension.CompareNoCase(L".sql") == 0) return LoadDatabaseSQL(path);
    return false;
}

// Linux XP2 RVA 0x2d32470
bool DatabaseLoader::LoadDatabaseXML(const ::Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    String::Buffer<260, String::WIDE_CHAR> filename;
    Path::GetFileName(path, filename.GetBufferWriter(), filename.GetBufferSize());
    String::Buffer<260, String::UTF8> identifier;
    identifier.TranslateFrom(filename);
    return static_cast<int>(m_XMLSerializer.LoadFromMemory(identifier.c_str(), m_TextReader.GetText(),
                                                           static_cast<std::size_t>(-1), m_QueryCache)) == 0;
}

} // namespace GameCore::Serializer

namespace Platform {

IO_RESULT OpenFile(const ::Types::IOPath*, FileData&);
IO_RESULT ReadFileAt(FileData&, std::size_t, std::size_t, MemoryBuffer&);
IO_RESULT CloseFile(FileData&);

} // namespace Platform

namespace GameCore {

// Linux XP2 RVA 0x2d32670
bool UTF8TextReader::Open(const ::Types::IOPath* szFilename) {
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

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d325a0
bool DatabaseLoader::LoadDatabaseSQL(const ::Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    return m_Connection.ExecuteMultiple(m_TextReader.GetText(), -1);
}

} // namespace GameCore::Serializer
