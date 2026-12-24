#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/FavoredReligionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8820
GameCore::Definition::FavoredReligion * FavoredReligionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233670
    auto* row = new FavoredReligion();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilizationType(nullptr);
    } else {
        row->SetCivilizationType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(2));
    }
    row->SetReligionType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f8920
const char * FavoredReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from FavoredReligions";
}

// Linux XP2 RVA 0x21f8930
const char * FavoredReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, LeaderType, ReligionType FROM FavoredReligions ORDER BY rowid";
}

} // namespace GameCore::Definition
