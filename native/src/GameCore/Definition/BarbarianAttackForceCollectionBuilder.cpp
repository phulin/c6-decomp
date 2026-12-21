#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e96a0
GameCore::Definition::BarbarianAttackForce * BarbarianAttackForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221bc0
    auto* row = new BarbarianAttackForce();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxTargetDifficulty(nullptr);
    } else {
        row->SetMaxTargetDifficulty(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMeleeTag(nullptr);
    } else {
        row->SetMeleeTag(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinTargetDifficulty(nullptr);
    } else {
        row->SetMinTargetDifficulty(query->GetText(4));
    }
    row->SetNumMeleeUnits(query->GetInt(5));
    row->SetNumRangeUnits(query->GetInt(6));
    row->SetNumSiegeUnits(query->GetInt(7));
    row->SetNumSupportUnits(query->GetInt(8));
    row->SetIsRaidingForce(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRangeTag(nullptr);
    } else {
        row->SetRangeTag(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSiegeTag(nullptr);
    } else {
        row->SetSiegeTag(query->GetText(11));
    }
    row->SetSpawnRate(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSupportTag(nullptr);
    } else {
        row->SetSupportTag(query->GetText(13));
    }
    return row;
}

// Linux XP2 RVA 0x21e9950
const char * BarbarianAttackForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianAttackForces";
}

// Linux XP2 RVA 0x21e9960
const char * BarbarianAttackForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, MaxTargetDifficulty, MeleeTag, MinTargetDifficulty, NumMeleeUnits, "
           "NumRangeUnits, NumSiegeUnits, NumSupportUnits, RaidingForce, RangeTag, SiegeTag, SpawnRate, "
           "SupportTag FROM BarbarianAttackForces ORDER BY rowid";
}

} // namespace GameCore::Definition
