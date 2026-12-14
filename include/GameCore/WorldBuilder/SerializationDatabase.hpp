#pragma once

#include "Database/Interfaces.hpp"
#include "XP2/Types.hpp"

#include <memory>

namespace GameCore::WorldBuilder {

class SerializationDatabase {
public:
    enum class ErrorCode : int {
        None = 0, FailedToOpen = 1, FailedToCreate = 2, FailedToLoad = 3, FailedToRestore = 4,
    };

    // XP2 declaration 0x2d72c70
    SerializationDatabase();
    // XP2 declaration 0x2d72c90
    // XP2 declaration 0x2d72e60
    virtual ~SerializationDatabase();
    // XP2 declaration 0x2d72d70
    bool Uninitialize();
    // XP2 declaration 0x2d72e80
    bool Validate();
    // XP2 declaration 0x2d72ea0
    GameCore::WorldBuilder::IDatabasePtr GetDatabaseConnection();
protected:
    // XP2 declaration 0x2d72eb0
    bool Bootstrap(Database::IDatabaseConnection1 * db);
public:
    // XP2 declaration 0x2d72fb0
    bool IsIntialized() const;
protected:
    // XP2 declaration 0x2d72fc0
    void InitializeBootstrap();
    // XP2 declaration 0x2d730c0
    bool Initialize();
public:
    // XP2 declaration 0x2d731a0
    // DWARF: GameCore::WorldBuilder::IDatabasePtr Create(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    GameCore::WorldBuilder::IDatabasePtr Create(const ::Types::IOPath * pszPath, ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d73320
    // DWARF: GameCore::WorldBuilder::IDatabasePtr Open(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    GameCore::WorldBuilder::IDatabasePtr Open(const ::Types::IOPath * pszPath, ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d73450
    static bool ColumnExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * pszTableName, const char * pszColumnName);
    // XP2 declaration 0x2d73540
    static bool TableExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * szTableName);
private:
    std::unique_ptr<Database::IDatabaseConnection1> m_DatabaseConnection;  // 0x8
    std::unique_ptr<Database::IDatabaseConnection1> m_BootstrapConnection;  // 0x10
};

} // namespace GameCore::WorldBuilder
