#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201490
GameCore::Definition::Leader * LeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d960
    auto* row = new Leader();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInheritFrom(nullptr);
    } else {
        row->SetInheritFrom(query->GetText(1));
    }
    row->SetIsIsBarbarianLeader(query->GetBool(2));
    row->SetLeaderType(query->GetText(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationList(nullptr);
    } else {
        row->SetOperationList(query->GetText(5));
    }
    row->SetSameSexPercentage(query->GetInt(6));
    row->SetSceneLayers(query->GetInt(7));
    row->SetSex(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x2201640
const char * LeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders";
}

// Linux XP2 RVA 0x2201650
const char * LeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, InheritFrom, IsBarbarianLeader, LeaderType, Name, OperationList, SameSexPercentage, "
           "SceneLayers, Sex FROM Leaders ORDER BY rowid";
}

} // namespace GameCore::Definition
