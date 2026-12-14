#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/named_mountain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203c40
NamedMountain* NamedMountainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<NamedMountain>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2203cf0
const char* NamedMountainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountains";
}

// Linux XP2 RVA 0x2203d00
const char* NamedMountainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedMountainType FROM NamedMountains ORDER BY rowid";
}

} // namespace GameCore::Definition
