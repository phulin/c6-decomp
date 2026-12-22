#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/Buffer.inl"

#include <cstring>

namespace GameCore::WorldBuilder {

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
