#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/UnitAiType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c680
UnitAiType* UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<UnitAiType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    row->SetIsPriority(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetBool(2)});
    row->SetTypeValue(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    return row.release();
}

// Linux XP2 RVA 0x221c7d0
const char* UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiTypes";
}

// Linux XP2 RVA 0x221c7e0
const char* UnitAiTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, Priority, TypeValue FROM UnitAiTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
