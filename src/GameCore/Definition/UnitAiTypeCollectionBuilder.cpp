#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c7d0
const char * UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiTypes";
}

// Linux XP2 RVA 0x221c7e0
const char * UnitAiTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, Priority, TypeValue FROM UnitAiTypes ORDER BY rowid";
}

// Linux XP2 RVA 0x221c680
UnitAiType * UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22755f0
    auto* row = new UnitAiType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPriority(Optional<bool>(nullptr));
    } else {
        row->SetIsPriority(Optional<bool>(query->GetBool(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTypeValue(Optional<int>(nullptr));
    } else {
        row->SetTypeValue(Optional<int>(query->GetInt(3)));
    }
    return row;
}

} // namespace GameCore::Definition
