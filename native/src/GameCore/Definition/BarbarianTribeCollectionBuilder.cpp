#include "GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9c10
GameCore::Definition::BarbarianTribe * BarbarianTribeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BarbarianTribe>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityAttackBoldness(query->GetInt(1));
    row->SetCityAttackOperation(query->GetText(2));
    row->SetDefenderTag(query->GetText(3));
    row->SetIsIsCoastal(query->GetBool(4));
    row->SetMeleeTag(query->GetText(5));
    row->SetName(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetPercentRangedUnits(query->GetInt(7));
    row->SetRaidingBehaviorTree(query->GetText(8));
    row->SetRaidingBoldness(query->GetInt(9));
    row->SetRangedTag(query->GetText(10));
    row->SetRequiredResource(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetResourceRange(query->GetInt(12));
    row->SetScoutingBehaviorTree(query->GetText(13));
    row->SetScoutTag(query->GetText(14));
    row->SetSiegeTag(query->GetText(15));
    row->SetSupportTag(query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(16));
    row->SetTribeType(query->GetText(17));
    row->SetTurnsToWarriorSpawn(query->GetInt(18));
    return row.release();
}

// Linux XP2 RVA 0x21e9f20
const char * BarbarianTribeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribes";
}

// Linux XP2 RVA 0x21e9f30
const char * BarbarianTribeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityAttackBoldness, CityAttackOperation, DefenderTag, IsCoastal, MeleeTag, Name, "
           "PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, RangedTag, RequiredResource, "
           "ResourceRange, ScoutingBehaviorTree, ScoutTag, SiegeTag, SupportTag, TribeType, TurnsToWarriorSpawn "
           "FROM BarbarianTribes ORDER BY rowid";
}

} // namespace GameCore::Definition
