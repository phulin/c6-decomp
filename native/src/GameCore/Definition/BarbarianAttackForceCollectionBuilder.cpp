#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e96a0
GameCore::Definition::BarbarianAttackForce * BarbarianAttackForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BarbarianAttackForce>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    row->SetMaxTargetDifficulty(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetMeleeTag(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetMinTargetDifficulty(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetNumMeleeUnits(query->GetInt(5));
    row->SetNumRangeUnits(query->GetInt(6));
    row->SetNumSiegeUnits(query->GetInt(7));
    row->SetNumSupportUnits(query->GetInt(8));
    row->SetIsRaidingForce(query->GetBool(9));
    row->SetRangeTag(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(10));
    row->SetSiegeTag(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetSpawnRate(query->GetInt(12));
    row->SetSupportTag(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(13));
    return row.release();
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
