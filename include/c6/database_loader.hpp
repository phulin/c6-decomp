#pragma once

#if 0 // XP2 scaffold
// GameCore::Serializer::DatabaseLoader
namespace GameCore::Serializer {
class DatabaseLoader {
public:
    // XP2 declaration 0x2d736d0
    ~DatabaseLoader();
    // XP2 declaration 0x2d32300
    DatabaseLoader(Database::IDatabaseConnection1 & connection, Platform::Allocator & textAllocator);
    // XP2 declaration 0x2d32380
    bool LoadDatabaseFile(const Types::IOPath * path);
    // XP2 declaration 0x2d325a0
    bool LoadDatabaseSQL(const Types::IOPath * path);
    // XP2 declaration 0x2d32470
    bool LoadDatabaseXML(const Types::IOPath * path);
private:
    Database::IDatabaseConnection1 & m_Connection;  // offset 0x0
    Database::QueryCache m_QueryCache;  // offset 0x8
    Database::XMLSerializer m_XMLSerializer;  // offset 0x58
    GameCore::UTF8TextReader m_TextReader;  // offset 0x2f0
};
}
#endif // XP2 scaffold
