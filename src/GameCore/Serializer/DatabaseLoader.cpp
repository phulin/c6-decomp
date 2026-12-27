#include "GameCore/Serializer/DatabaseLoader.hpp"
#include "GameCore/UTF8TextReader.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "String/Buffer.inl"
#include "au/GameCore/Serializer/DatabaseLoader.cpp.h"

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
bool DatabaseLoader::LoadDatabaseFile(const Types::IOPath* path) {
    String::Buffer<260, String::WIDE_CHAR> extension;
    Path::GetFileExtension(path, extension.GetBufferWriter(), extension.GetBufferSize());
    if (extension.CompareNoCase(L".xml") == 0) return LoadDatabaseXML(path);
    if (extension.CompareNoCase(L".sql") == 0) return LoadDatabaseSQL(path);
    return false;
}

// Linux XP2 RVA 0x2d32470
bool DatabaseLoader::LoadDatabaseXML(const Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    String::Buffer<260, String::WIDE_CHAR> filename;
    Path::GetFileName(path, filename.GetBufferWriter(), filename.GetBufferSize());
    String::Buffer<260, String::UTF8> identifier;
    identifier.TranslateFrom(filename);
    return static_cast<int>(m_XMLSerializer.LoadFromMemory(identifier.c_str(), m_TextReader.GetText(),
                                                           static_cast<std::size_t>(-1), m_QueryCache)) == 0;
}

// Linux XP2 RVA 0x2d325a0
bool DatabaseLoader::LoadDatabaseSQL(const Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    return m_Connection.ExecuteMultiple(m_TextReader.GetText(), -1);
}

} // namespace GameCore::Serializer
