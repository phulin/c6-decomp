#include "CivTech/Libs/FileSystem/Common/Path_Builder.h"
#include "Civ6/Src/GameCore/Shared/DatabaseLoader.h"
#include "Civ6/Src/GameCore/Shared/TempReaders.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include <cstring>

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d32300
DatabaseLoader::DatabaseLoader(::Database::IDatabaseConnection1 & connection,
                               ::Platform::Allocator & textAllocator)
    : m_Connection(connection), m_QueryCache(connection), m_XMLSerializer(connection, true),
      m_TextReader(textAllocator) {}

// Linux XP2 RVA 0x2d32380
bool DatabaseLoader::LoadDatabaseFile(const ::Types::IOPath* path) {
    String::Buffer<260, String::IOPathEncoding> extension;
    Path::GetFileExtension(path, extension.GetBufferWriter(), extension.GetBufferSize());
    if (extension.CompareNoCase(IOPATH(".xml")) == 0) return LoadDatabaseXML(path);
    if (extension.CompareNoCase(IOPATH(".sql")) == 0) return LoadDatabaseSQL(path);
    return false;
}

// Linux XP2 RVA 0x2d32470
bool DatabaseLoader::LoadDatabaseXML(const ::Types::IOPath* path) {
    bool result = false;
    if (m_TextReader.Open(path)) {
        String::Buffer<260, String::IOPathEncoding> filename;
        Path::GetFileName(path, filename.GetBufferWriter(), filename.GetBufferSize());
        String::Buffer<260, String::UTF8> identifier;
        identifier.TranslateFrom(filename);
        result = static_cast<int>(m_XMLSerializer.LoadFromMemory(identifier.c_str(), m_TextReader.GetText(),
                                                                 static_cast<std::size_t>(-1), m_QueryCache)) == 0;
    }
    return result;
}

} // namespace GameCore::Serializer

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d325a0
bool DatabaseLoader::LoadDatabaseSQL(const ::Types::IOPath* path) {
    if (m_TextReader.Open(path)) {
        return m_Connection.ExecuteMultiple(m_TextReader.GetText(), -1);
    }
    return false;
}

} // namespace GameCore::Serializer
