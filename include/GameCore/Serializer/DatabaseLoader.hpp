#pragma once

#include "Database/QueryCache.hpp"
#include "Database/XMLSerializer.hpp"
#include "GameCore/UTF8TextReader.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Serializer {

class DatabaseLoader {
public:
    // XP2 declaration 0x2d32300
    DatabaseLoader(Database::IDatabaseConnection1 & connection, Platform::Allocator & textAllocator);
    // XP2 declaration 0x2d32380
    bool LoadDatabaseFile(const ::Types::IOPath * path);
    // XP2 declaration 0x2d32470
    bool LoadDatabaseXML(const ::Types::IOPath * path);
    // XP2 declaration 0x2d325a0
    bool LoadDatabaseSQL(const ::Types::IOPath * path);
    // XP2 declaration 0x2d736d0
    ~DatabaseLoader();
private:
    Database::IDatabaseConnection1 & m_Connection;  // 0x0
    Database::QueryCache m_QueryCache;  // 0x8
    Database::XMLSerializer m_XMLSerializer;  // 0x58
    GameCore::UTF8TextReader m_TextReader;  // 0x2f0
};

} // namespace GameCore::Serializer
