#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"

#include <cstring>
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/DatabaseLogger.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Shared/DatabaseHashFunction.h"
#include "Civ6/Src/GameCore/Shared/DatabaseLoader.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPathList.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Database/include/Database_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"

namespace Database {
IDatabaseConnection1* CreateConnection(const char*, int, IDatabaseLogger*);
} // namespace Database

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d72c90
// Linux XP2 RVA 0x2d72e60
SerializationDatabase::~SerializationDatabase() {
    if (m_BootstrapConnection) {
        if (m_BootstrapConnection->QueryCount() > 0)
            m_BootstrapConnection->LogWarning("Attempting to shutdown database with outstanding queries.");
        m_BootstrapConnection->Close();
        m_BootstrapConnection.reset();
    }
    Uninitialize();
}

// Linux XP2 RVA 0x2d72d70
bool SerializationDatabase::Uninitialize() {
    if (m_DatabaseConnection) {
        const int count = m_DatabaseConnection->QueryCount();
        if (count > 0) {
            m_DatabaseConnection->LogWarning("Attempting to shutdown database with outstanding queries.");
            for (int i = 0; i < count; ++i) {
                const char* sql = m_DatabaseConnection->QuerySQL(i);
                m_DatabaseConnection->LogMessage(String::Format("Outstanding query: %s", sql).c_str());
            }
        }
        m_DatabaseConnection->Close();
        m_DatabaseConnection.reset();
    }
    return true;
}

// Linux XP2 RVA 0x2d72ea0
IDatabasePtr SerializationDatabase::GetDatabaseConnection() {
    return m_DatabaseConnection.get();
}

// Linux XP2 RVA 0x2d72fb0
bool SerializationDatabase::IsIntialized() const {
    return m_DatabaseConnection != nullptr;
}

// Linux XP2 RVA 0x2d73450
bool SerializationDatabase::ColumnExists(IDatabasePtr db, const char* table, const char* column) {
    String::Buffer<256, String::ASCII> sql;
    sql.Format("PRAGMA table_info('%s')", table);
    Database::QueryPtr rows(db->Query(sql.c_str(), -1));
    if (!rows) return false;
    while (rows->Step()) {
        const char* name = rows->GetText(1);
        if (name && std::strcmp(name, column) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d72eb0
bool SerializationDatabase::Bootstrap(Database::IDatabaseConnection1* db) {
    if (!db) return false;
#ifndef C6_HEADLESS
    Platform::TempHeapFallbackAllocator<54, 0> allocator;
    Serializer::DatabaseLoader loader(*db, allocator);
    Interfaces::PathList paths;
    Context::Globals::GetEngineUtility()->GetPathList("WorldBuilder/SerializationSchema", paths);
    for (const auto& path : paths) loader.LoadDatabaseFile(path.c_str());
#endif
    return true;
}

// Linux XP2 RVA 0x2d72fc0
void SerializationDatabase::InitializeBootstrap() {
    if (m_BootstrapConnection) return;
    m_BootstrapConnection.reset(Database::CreateConnection(":memory:", 0x46, new DatabaseLogger("WorldBuilder")));
    if (m_BootstrapConnection) {
        m_BootstrapConnection->RegisterFunction("Make_Hash", 1, true, new Serializer::DatabaseHashFunction());
        if (!Bootstrap(m_BootstrapConnection.get())) {
            m_BootstrapConnection->Close();
            m_BootstrapConnection.reset();
        }
    }
}

// Linux XP2 RVA 0x2d730c0
bool SerializationDatabase::Initialize() {
    InitializeBootstrap();
    std::unique_ptr<Database::IDatabaseConnection1> connection(
        Database::CreateConnection(":memory:", 0x46, new DatabaseLogger("WorldBuilder")));
    if (connection) {
        connection->RegisterFunction("Make_Hash", 1, true, new Serializer::DatabaseHashFunction());
        m_DatabaseConnection = std::move(connection);
    }
    return m_DatabaseConnection != nullptr;
}

// Linux XP2 RVA 0x2d73320
IDatabasePtr SerializationDatabase::Open(const ::Types::IOPath* pszPath, ErrorCode* pkErrorCode) {
    ErrorCode result = ErrorCode::FailedToOpen;
    if (pszPath) {
        Uninitialize();
        InitializeBootstrap();
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::UTF8> path;
        path.TranslateFrom<String::WIDE_CHAR>(pszPath);
        std::unique_ptr<Database::IDatabaseConnection1> connection(
            Database::CreateConnection(path.c_str(), 0x41, new DatabaseLogger("WorldBuilder")));
        if (connection) {
            Initialize();
            result = ErrorCode::None;
            if (!m_DatabaseConnection->RestoreFrom(connection.get())) {
                result = ErrorCode::FailedToLoad;
                if (m_BootstrapConnection) m_DatabaseConnection->RestoreFrom(m_BootstrapConnection.get());
            }
        }
    }
    if (pkErrorCode) *pkErrorCode = result;
    return m_DatabaseConnection.get();
}

// Linux XP2 RVA 0x2d73540
bool SerializationDatabase::TableExists(IDatabasePtr pkDatabase, const char* szTableName) {
    String::Buffer<256, String::ASCII> sql;
    sql.Format("SELECT name FROM sqlite_master WHERE type='table' AND name='%s';", szTableName);
    Database::QueryPtr rows(pkDatabase->Query(sql.c_str(), -1));
    return rows ? rows->Step() : false;
}

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {
SerializationDatabase::SerializationDatabase() = default;
}
