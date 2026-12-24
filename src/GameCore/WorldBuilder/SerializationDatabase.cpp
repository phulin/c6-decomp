#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/Buffer.inl"
#include "String/TempT.inl"

#include <cstring>

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d72c70
SerializationDatabase::SerializationDatabase() = default;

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

} // namespace GameCore::WorldBuilder
