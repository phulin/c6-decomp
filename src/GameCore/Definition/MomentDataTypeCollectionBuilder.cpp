#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203160
const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentDataTypes";
}

// Linux XP2 RVA 0x2203170
const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentDataType, Name FROM MomentDataTypes ORDER BY rowid";
}

// Linux XP2 RVA 0x2203070
MomentDataType * MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f320
    auto* row = new MomentDataType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentDataType(query->GetText(1));
    row->SetName(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(2)));
    return row;
}

} // namespace GameCore::Definition
