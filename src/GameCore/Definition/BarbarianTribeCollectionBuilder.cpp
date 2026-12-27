#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9c10
GameCore::Definition::BarbarianTribe * BarbarianTribeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221f40
    auto* row = new BarbarianTribe();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityAttackBoldness(query->GetInt(1));
    row->SetCityAttackOperation(query->GetText(2));
    row->SetDefenderTag(query->GetText(3));
    row->SetIsIsCoastal(query->GetBool(4));
    row->SetMeleeTag(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(6));
    }
    row->SetPercentRangedUnits(query->GetInt(7));
    row->SetRaidingBehaviorTree(query->GetText(8));
    row->SetRaidingBoldness(query->GetInt(9));
    row->SetRangedTag(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredResource(nullptr);
    } else {
        row->SetRequiredResource(query->GetText(11));
    }
    row->SetResourceRange(query->GetInt(12));
    row->SetScoutingBehaviorTree(query->GetText(13));
    row->SetScoutTag(query->GetText(14));
    row->SetSiegeTag(query->GetText(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSupportTag(nullptr);
    } else {
        row->SetSupportTag(query->GetText(16));
    }
    row->SetTribeType(query->GetText(17));
    row->SetTurnsToWarriorSpawn(query->GetInt(18));
    return row;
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
