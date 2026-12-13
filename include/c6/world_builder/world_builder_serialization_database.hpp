#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::SerializationDatabase
namespace GameCore::WorldBuilder {
class SerializationDatabase {
public:
    // XP2 declaration 0x2d72c70
    SerializationDatabase();
    // XP2 declaration 0x2d72c90
    // XP2 declaration 0x2d72e60
    virtual ~SerializationDatabase();  // virtual slot 0
private:
    enum class ErrorCode : int { None = 0, FailedToOpen = 1, FailedToCreate = 2, FailedToLoad = 3, FailedToRestore = 4, };
public:
    // XP2 declaration 0x2d72d70
    bool Uninitialize();
    // XP2 declaration 0x2d72fb0
    bool IsIntialized() const;
    // XP2 declaration 0x2d72e80
    bool Validate();
    // XP2 declaration 0x2d731a0
    GameCore::WorldBuilder::IDatabasePtr Create(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d73320
    GameCore::WorldBuilder::IDatabasePtr Open(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d72ea0
    GameCore::WorldBuilder::IDatabasePtr GetDatabaseConnection();
    // XP2 declaration 0x2d73450
    static bool ColumnExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * pszTableName, const char * pszColumnName);
    // XP2 declaration 0x2d73540
    static bool TableExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * szTableName);
protected:
    // XP2 declaration 0x2d72eb0
    bool Bootstrap(Database::IDatabaseConnection1 * db);
    // XP2 declaration 0x2d730c0
    bool Initialize();
    // XP2 declaration 0x2d72fc0
    void InitializeBootstrap();
private:
    std::__1::unique_ptr<Database::IDatabaseConnection1, std::__1::default_delete<Database::IDatabaseConnection1> > m_DatabaseConnection;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseConnection1, std::__1::default_delete<Database::IDatabaseConnection1> > m_BootstrapConnection;  // offset 0x10
};
}
#endif // XP2 scaffold
