#include "GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2e40
GameCore::Definition::DiplomaticAction_XP1 * DiplomaticAction_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<DiplomaticAction_XP1>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAllianceType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetDiplomaticActionType(query->GetText(2));
    row->SetIsRequiresAllianceSoonToEnd(query->GetBool(3));
    row->SetIsRequiresBrokenPromise(query->GetBool(4));
    row->SetIsRequiresDifferentLateGovernment(query->GetBool(5));
    row->SetRequiresGoldenAgeCommemorationType(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    return row.release();
}

// Linux XP2 RVA 0x21f2fa0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions_XP1";
}

// Linux XP2 RVA 0x21f2fb0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, DiplomaticActionType, RequiresAllianceSoonToEnd, RequiresBrokenPromise, "
           "RequiresDifferentLateGovernment, RequiresGoldenAgeCommemorationType FROM DiplomaticActions_XP1 ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition
