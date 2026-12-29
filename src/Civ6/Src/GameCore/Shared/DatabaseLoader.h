#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace Platform { class Allocator; }

#include "CivTech/Libs/Database/include/DatabaseUtility_QueryCache.h"
#include "CivTech/Libs/Database/include/DatabaseUtility_XmlSerializer.h"
#include "Civ6/Src/GameCore/Shared/TempReaders.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

namespace GameCore::Serializer {

class DatabaseLoader {
    ::Database::IDatabaseConnection1 & m_Connection;
    ::Database::QueryCache m_QueryCache;
    ::Database::XMLSerializer m_XMLSerializer;
    GameCore::UTF8TextReader m_TextReader;
public:
    // XP2 declaration 0x2d32300
    DatabaseLoader(::Database::IDatabaseConnection1 & connection, ::Platform::Allocator & textAllocator);
    // XP2 declaration 0x2d32380
    bool LoadDatabaseFile(const ::Types::IOPath * path);
    // XP2 declaration 0x2d325a0
    bool LoadDatabaseSQL(const ::Types::IOPath * path);
    // XP2 declaration 0x2d32470
    bool LoadDatabaseXML(const ::Types::IOPath * path);
};

} // namespace GameCore::Serializer

#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
