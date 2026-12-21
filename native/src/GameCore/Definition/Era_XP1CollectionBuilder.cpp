#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f80f0
const char * Era_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP1";
}

// Linux XP2 RVA 0x21f8100
const char * Era_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, GameEraMaximumTurns, GameEraMinimumTurns, LiberatedEnvoys FROM Eras_XP1 ORDER"
           " BY rowid";
}

// Linux XP2 RVA 0x21f7f80
Era_XP1 * Era_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232e80
    auto* row = new Era_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    row->SetGameEraMaximumTurns(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(2)));
    row->SetGameEraMinimumTurns(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(3)));
    row->SetLiberatedEnvoys(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
