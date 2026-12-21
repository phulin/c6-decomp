#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea050
GameCore::Definition::BarbarianTribeForce * BarbarianTribeForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22224e0
    auto* row = new BarbarianTribeForce();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSpecificTribeType(nullptr);
    } else {
        row->SetSpecificTribeType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTribeType(nullptr);
    } else {
        row->SetTribeType(query->GetText(3));
    }
    return row;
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
