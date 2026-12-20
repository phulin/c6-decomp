#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea050
GameCore::Definition::BarbarianTribeForce * BarbarianTribeForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BarbarianTribeForce>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    row->SetSpecificTribeType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetTribeType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21ea150
const char * BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeForces";
}

// Linux XP2 RVA 0x21ea160
const char * BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, SpecificTribeType, TribeType FROM BarbarianTribeForces ORDER BY rowid";
}

} // namespace GameCore::Definition
